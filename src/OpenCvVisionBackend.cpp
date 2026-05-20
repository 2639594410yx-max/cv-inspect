#include "cvdi/VisionBackend.hpp"

#include "cvdi/Algorithm/DefectFeatures.hpp"

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace cvdi {
namespace {

int makeOdd(int value) {
    if (value < 3) {
        return 3;
    }
    return value % 2 == 0 ? value + 1 : value;
}

cv::Scalar colorFor(DefectType type) {
    switch (type) {
    case DefectType::Scratch:
        return {0, 180, 255};
    case DefectType::Spot:
        return {0, 80, 255};
    case DefectType::EdgeChip:
        return {255, 80, 0};
    case DefectType::Unknown:
        return {255, 0, 255};
    }
    return {255, 0, 255};
}

std::string stemForDebug(const std::filesystem::path& imagePath) {
    if (imagePath.empty()) {
        return "image";
    }
    return imagePath.stem().string();
}

void saveDebugImage(const InspectorConfig& config,
                    const std::filesystem::path& stem,
                    const std::string& suffix,
                    const cv::Mat& image) {
    if (!config.debug || config.debugDir.empty()) {
        return;
    }

    std::filesystem::create_directories(config.debugDir);
    const auto outputPath = config.debugDir / (stem.string() + "_" + suffix + ".png");
    cv::imwrite(outputPath.string(), image);
}

class OpenCvVisionBackend final : public VisionBackend {
public:
    explicit OpenCvVisionBackend(InspectorConfig config)
        : config_(std::move(config)) {
        config_.blurKernel = makeOdd(config_.blurKernel);
        config_.backgroundKernel = makeOdd(config_.backgroundKernel);
        config_.morphologyKernel = makeOdd(config_.morphologyKernel);
    }

    InspectionResult inspectFile(const std::filesystem::path& imagePath) const override {
        const cv::Mat image = cv::imread(imagePath.string(), cv::IMREAD_COLOR);
        if (image.empty()) {
            throw std::runtime_error("Failed to read image: " + imagePath.string());
        }
        return inspectImage(image, imagePath);
    }

    InspectionResult inspectImage(const cv::Mat& image,
                                  const std::filesystem::path& imagePath = {}) const override {
        if (image.empty()) {
            throw std::invalid_argument("inspectImage received an empty image");
        }

        cv::Mat bgr;
        if (image.channels() == 1) {
            cv::cvtColor(image, bgr, cv::COLOR_GRAY2BGR);
        } else if (image.channels() == 4) {
            cv::cvtColor(image, bgr, cv::COLOR_BGRA2BGR);
        } else {
            bgr = image.clone();
        }

        cv::Mat gray;
        cv::cvtColor(bgr, gray, cv::COLOR_BGR2GRAY);

        const auto debugStem = stemForDebug(imagePath);
        cv::Mat mask = buildDefectMask(gray, debugStem);
        std::vector<Defect> defects = extractDefects(gray, mask);

        InspectionResult result;
        result.imagePath = imagePath;
        result.width = bgr.cols;
        result.height = bgr.rows;
        result.defects = std::move(defects);
        result.annotatedImage = annotate(bgr, result.defects);
        return result;
    }

private:
    InspectorConfig config_;

    cv::Mat buildDefectMask(const cv::Mat& gray,
                            const std::filesystem::path& debugStem) const {
        cv::Mat denoised;
        cv::GaussianBlur(gray, denoised, {config_.blurKernel, config_.blurKernel}, 0.0);
        saveDebugImage(config_, debugStem, "01_gray", gray);
        saveDebugImage(config_, debugStem, "02_denoised", denoised);

        cv::Mat background;
        cv::GaussianBlur(denoised, background, {config_.backgroundKernel, config_.backgroundKernel}, 0.0);

        cv::Mat localContrast;
        cv::absdiff(denoised, background, localContrast);
        saveDebugImage(config_, debugStem, "03_local_contrast", localContrast);

        cv::Mat contrastMask;
        cv::threshold(localContrast, contrastMask, 0.0, 255.0, cv::THRESH_BINARY | cv::THRESH_OTSU);

        if (config_.minContrast > 0.0) {
            cv::Mat minContrastMask;
            cv::threshold(localContrast, minContrastMask, config_.minContrast, 255.0, cv::THRESH_BINARY);
            cv::bitwise_and(contrastMask, minContrastMask, contrastMask);
        }

        cv::Mat edges;
        cv::Canny(denoised, edges, 60.0, 150.0);

        cv::Mat mask;
        cv::bitwise_or(contrastMask, edges, mask);
        saveDebugImage(config_, debugStem, "04_raw_mask", mask);

        const cv::Mat kernel = cv::getStructuringElement(
            cv::MORPH_RECT,
            {config_.morphologyKernel, config_.morphologyKernel});

        cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, kernel, {-1, -1}, 2);
        cv::morphologyEx(mask, mask, cv::MORPH_OPEN, kernel, {-1, -1}, 1);
        saveDebugImage(config_, debugStem, "05_clean_mask", mask);

        return mask;
    }

    std::vector<Defect> extractDefects(const cv::Mat& gray, const cv::Mat& mask) const {
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

        const double imageArea = static_cast<double>(gray.rows * gray.cols);
        std::vector<Defect> defects;
        defects.reserve(contours.size());

        for (const auto& contour : contours) {
            const double area = cv::contourArea(contour);
            if (area < config_.minArea || area > imageArea * config_.maxAreaRatio) {
                continue;
            }

            const auto features = alg::computeContourFeatures(contour, gray.size());
            const cv::Rect box = features.boundingBox;
            if (box.width <= 1 || box.height <= 1) {
                continue;
            }

            const double contrast = alg::computeLocalContrast(gray, contour, box);

            if (contrast < config_.minContrast) {
                continue;
            }

            Defect defect;
            defect.boundingBox = box;
            defect.centroid = features.centroid;
            defect.area = features.area;
            defect.contrast = contrast;
            defect.aspectRatio = features.aspectRatio;
            defect.fillRatio = features.fillRatio;
            defect.circularity = features.circularity;
            defect.solidity = features.solidity;
            defect.edgeDistance = features.edgeDistance;
            defect.type = classify(box, area, gray.size());
            defect.score = alg::computeDefectScore(features, contrast, config_.minContrast);
            defects.push_back(defect);
        }

        std::sort(defects.begin(), defects.end(), [](const Defect& lhs, const Defect& rhs) {
            return lhs.score > rhs.score;
        });

        return defects;
    }

    cv::Mat annotate(const cv::Mat& image, const std::vector<Defect>& defects) const {
        cv::Mat annotated = image.clone();

        for (std::size_t i = 0; i < defects.size(); ++i) {
            const auto& defect = defects[i];
            const cv::Scalar color = colorFor(defect.type);
            cv::rectangle(annotated, defect.boundingBox, color, 2);

            const std::string label = "#" + std::to_string(i + 1) + " " + toString(defect.type) +
                                      " " + std::to_string(static_cast<int>(defect.score * 100.0)) + "%";
            const cv::Point labelOrigin(
                defect.boundingBox.x,
                std::max(16, defect.boundingBox.y - 6));
            cv::putText(annotated, label, labelOrigin, cv::FONT_HERSHEY_SIMPLEX, 0.45, color, 1, cv::LINE_AA);
            cv::circle(annotated, defect.centroid, 3, color, cv::FILLED);
        }

        const std::string summary = "defects: " + std::to_string(defects.size());
        cv::putText(annotated, summary, {12, 24}, cv::FONT_HERSHEY_SIMPLEX, 0.7, {20, 220, 20}, 2, cv::LINE_AA);
        return annotated;
    }

    DefectType classify(const cv::Rect& box, double area, const cv::Size& imageSize) const {
        const double aspect = static_cast<double>(std::max(box.width, box.height)) /
                              static_cast<double>(std::max(1, std::min(box.width, box.height)));
        const bool nearEdge = box.x < imageSize.width * 0.05 ||
                              box.y < imageSize.height * 0.05 ||
                              box.br().x > imageSize.width * 0.95 ||
                              box.br().y > imageSize.height * 0.95;

        if (nearEdge && area > config_.minArea * 3.0) {
            return DefectType::EdgeChip;
        }
        if (aspect >= 4.0) {
            return DefectType::Scratch;
        }
        if (aspect < 2.0) {
            return DefectType::Spot;
        }
        return DefectType::Unknown;
    }
};

} // namespace

std::unique_ptr<VisionBackend> createOpenCvVisionBackend(InspectorConfig config) {
    return std::make_unique<OpenCvVisionBackend>(std::move(config));
}

} // namespace cvdi
