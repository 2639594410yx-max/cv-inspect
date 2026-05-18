#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include <filesystem>
#include <iostream>
#include <random>
#include <string>

namespace {

void addNoise(cv::Mat& image, std::mt19937& rng) {
    std::normal_distribution<double> noise(0.0, 5.0);
    for (int y = 0; y < image.rows; ++y) {
        auto* row = image.ptr<unsigned char>(y);
        for (int x = 0; x < image.cols; ++x) {
            const int value = static_cast<int>(row[x] + noise(rng));
            row[x] = static_cast<unsigned char>(std::clamp(value, 0, 255));
        }
    }
}

cv::Mat makeSample(int width, int height, int index) {
    cv::Mat image(height, width, CV_8UC1, cv::Scalar(185));
    std::mt19937 rng(42 + index);

    for (int y = 0; y < height; ++y) {
        const double shade = 10.0 * static_cast<double>(y) / static_cast<double>(height);
        for (int x = 0; x < width; ++x) {
            image.at<unsigned char>(y, x) = static_cast<unsigned char>(image.at<unsigned char>(y, x) + shade);
        }
    }

    addNoise(image, rng);

    cv::line(image, {80, 130 + index * 30}, {width - 110, 180 + index * 20}, cv::Scalar(70), 3, cv::LINE_AA);
    cv::ellipse(image, {width / 2, height / 2}, {32, 22}, 15.0, 0.0, 360.0, cv::Scalar(55), cv::FILLED);
    cv::circle(image, {width - 150, 130}, 24 + index * 3, cv::Scalar(235), cv::FILLED);
    cv::rectangle(image, {0, height - 120}, {55 + index * 8, height - 60}, cv::Scalar(60), cv::FILLED);

    cv::Mat bgr;
    cv::cvtColor(image, bgr, cv::COLOR_GRAY2BGR);
    return bgr;
}

} // namespace

int main(int argc, char** argv) {
    const std::filesystem::path outputDir = argc > 1 ? argv[1] : "samples";
    std::filesystem::create_directories(outputDir);

    for (int i = 0; i < 3; ++i) {
        const cv::Mat sample = makeSample(960, 540, i);
        const auto path = outputDir / ("sample_" + std::to_string(i + 1) + ".png");
        cv::imwrite(path.string(), sample);
        std::cout << "wrote " << path.string() << '\n';
    }
    return 0;
}
