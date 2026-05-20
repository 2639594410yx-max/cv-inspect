#include "cvdi/DefectInspector.hpp"
#include "cvdi/Logger.hpp"
#include "cvdi/Profile.hpp"
#include "cvdi/ReportWriter.hpp"

#include <opencv2/imgproc.hpp>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

void require(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

cv::Mat makeSyntheticDefectImage() {
    cv::Mat image(360, 640, CV_8UC1, cv::Scalar(185));
    cv::line(image, {80, 90}, {560, 125}, cv::Scalar(70), 4, cv::LINE_AA);
    cv::ellipse(image, {320, 210}, {28, 20}, 12.0, 0.0, 360.0, cv::Scalar(55), cv::FILLED);
    cv::rectangle(image, {0, 280}, {52, 330}, cv::Scalar(60), cv::FILLED);

    cv::Mat bgr;
    cv::cvtColor(image, bgr, cv::COLOR_GRAY2BGR);
    return bgr;
}

bool containsType(const std::vector<cvdi::Defect>& defects, cvdi::DefectType type) {
    return std::any_of(defects.begin(), defects.end(), [&](const cvdi::Defect& defect) {
        return defect.type == type;
    });
}

std::string readText(const std::filesystem::path& path) {
    std::ifstream in(path);
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

} // namespace

int main() {
    try {
        cvdi::InspectorConfig config;
        config.minArea = 30.0;
        config.minContrast = 10.0;

        const auto profiles = cvdi::builtInProfiles();
        require(profiles.size() == 3, "expected three built-in profiles");
        require(cvdi::profileByName("balanced").config.minContrast > 0.0, "invalid balanced profile");
        require(cvdi::profileByName("sensitive").config.minArea <
                    cvdi::profileByName("strict").config.minArea,
                "profile sensitivity ordering is invalid");
        require(cvdi::visionBackendKindFromString("opencv") == cvdi::VisionBackendKind::OpenCv,
                "opencv backend parsing failed");
        require(cvdi::visionBackendKindFromString("cv") == cvdi::VisionBackendKind::OpenCv,
                "cv backend alias parsing failed");
        require(cvdi::visionBackendKindFromString("halcon") == cvdi::VisionBackendKind::Halcon,
                "halcon backend parsing failed");
        require(cvdi::toString(cvdi::VisionBackendKind::OpenCv) == "opencv",
                "opencv backend string conversion failed");

        cvdi::DefectInspector inspector(config);
        const cv::Mat image = makeSyntheticDefectImage();
        const auto result = inspector.inspectImage(image, "synthetic.png");

        require(result.width == image.cols, "result width mismatch");
        require(result.height == image.rows, "result height mismatch");
        require(result.defects.size() >= 3, "expected at least three synthetic defects");
        require(containsType(result.defects, cvdi::DefectType::Scratch), "missing scratch defect");
        require(containsType(result.defects, cvdi::DefectType::Spot), "missing spot defect");
        require(containsType(result.defects, cvdi::DefectType::EdgeChip), "missing edge chip defect");
        require(!result.annotatedImage.empty(), "annotated image is empty");
        for (const auto& defect : result.defects) {
            require(defect.aspectRatio >= 1.0, "invalid aspect ratio");
            require(defect.fillRatio >= 0.0 && defect.fillRatio <= 1.0, "invalid fill ratio");
            require(defect.circularity >= 0.0 && defect.circularity <= 1.0, "invalid circularity");
            require(defect.solidity >= 0.0 && defect.solidity <= 1.0, "invalid solidity");
            require(defect.edgeDistance >= 0.0 && defect.edgeDistance <= 1.0, "invalid edge distance");
            require(defect.score >= 0.0 && defect.score <= 1.0, "invalid score");
        }

        const std::filesystem::path testOut = std::filesystem::temp_directory_path() / "cvdi_test_report";
        std::filesystem::create_directories(testOut);
        cvdi::ReportWriter::writeCsv(testOut / "defects.csv", {result});
        cvdi::ReportWriter::writeJson(testOut / "defects.json", {result});
        require(std::filesystem::exists(testOut / "defects.csv"), "CSV report was not written");
        require(std::filesystem::exists(testOut / "defects.json"), "JSON report was not written");

        const auto logPath = testOut / "logs" / "cvdi.log";
        cvdi::LoggerOptions options;
        options.logPath = logPath;
        options.component = "test";
        options.minLevel = cvdi::LogLevel::Warning;
        options.maxFileBytes = 96;
        options.consoleEnabled = false;
        cvdi::Logger logger(options);
        logger.debug("hidden debug");
        logger.info("hidden info");
        logger.warning("visible warning");
        logger.error("visible error");
        logger.error("trigger rotation with a deliberately long error message");

        require(std::filesystem::exists(logPath), "log file was not written");
        require(std::filesystem::exists(logPath.string() + ".1"), "rotated log file was not written");
        const auto activeLog = readText(logPath);
        const auto rotatedLog = readText(logPath.string() + ".1");
        require((activeLog + rotatedLog).find("[test]") != std::string::npos, "log component missing");
        require((activeLog + rotatedLog).find("visible warning") != std::string::npos, "warning missing");
        require((activeLog + rotatedLog).find("visible error") != std::string::npos, "error missing");
        require((activeLog + rotatedLog).find("hidden info") == std::string::npos, "log level filter failed");

        std::cout << "cvdi_tests passed\n";
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "cvdi_tests failed: " << ex.what() << '\n';
        return 1;
    }
}
