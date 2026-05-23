#include "cvdi/Algorithm/DefectFeatures.hpp"

#include <opencv2/imgproc.hpp>

#include <algorithm>
#include <cmath>

namespace cvdi::alg {
namespace {

double clamp01(double value) {
    return std::clamp(value, 0.0, 1.0);
}

} // namespace

ContourFeatures computeContourFeatures(const std::vector<cv::Point>& contour,
                                       const cv::Size& imageSize) {
    ContourFeatures features;
    features.area = std::max(0.0, cv::contourArea(contour));
    features.perimeter = std::max(0.0, cv::arcLength(contour, true));
    features.boundingBox = cv::boundingRect(contour);

    const int minSide = std::max(1, std::min(features.boundingBox.width, features.boundingBox.height));
    const int maxSide = std::max(features.boundingBox.width, features.boundingBox.height);
    features.aspectRatio = static_cast<double>(maxSide) / static_cast<double>(minSide);

    const double boxArea = std::max(1, features.boundingBox.area());
    features.fillRatio = clamp01(features.area / boxArea);

    if (features.perimeter > 1e-6) {
        features.circularity = clamp01(4.0 * CV_PI * features.area / (features.perimeter * features.perimeter));
    }

    std::vector<cv::Point> hull;
    cv::convexHull(contour, hull);
    const double hullArea = std::max(1.0, cv::contourArea(hull));
    features.solidity = clamp01(features.area / hullArea);

    const cv::Moments moments = cv::moments(contour);
    features.centroid = {
        features.boundingBox.x + features.boundingBox.width * 0.5,
        features.boundingBox.y + features.boundingBox.height * 0.5
    };
    if (std::abs(moments.m00) > 1e-6) {
        features.centroid = {moments.m10 / moments.m00, moments.m01 / moments.m00};
    }

    const double left = static_cast<double>(features.boundingBox.x);
    const double top = static_cast<double>(features.boundingBox.y);
    const double right = static_cast<double>(imageSize.width - features.boundingBox.br().x);
    const double bottom = static_cast<double>(imageSize.height - features.boundingBox.br().y);
    const double minDistance = std::max(0.0, std::min({left, top, right, bottom}));
    const double normalizer = std::max(1.0, std::min(imageSize.width, imageSize.height) * 0.5);
    features.edgeDistance = clamp01(minDistance / normalizer);

    return features;
}

double computeLocalContrast(const cv::Mat& gray,
                            const std::vector<cv::Point>& contour,
                            const cv::Rect& boundingBox) {
    cv::Mat contourMask = cv::Mat::zeros(gray.size(), CV_8UC1);
    cv::drawContours(contourMask, std::vector<std::vector<cv::Point>>{contour}, 0, 255, cv::FILLED);

    cv::Scalar meanInside;
    cv::Scalar stddevInside;
    cv::meanStdDev(gray, meanInside, stddevInside, contourMask);

    const int expandedX = std::max(0, boundingBox.x - boundingBox.width);
    const int expandedY = std::max(0, boundingBox.y - boundingBox.height);
    const cv::Rect expanded(
        expandedX,
        expandedY,
        std::min(gray.cols - expandedX, boundingBox.width * 3),
        std::min(gray.rows - expandedY, boundingBox.height * 3));

    const double localMean = cv::mean(gray(expanded))[0];
    return std::abs(localMean - meanInside[0]) + stddevInside[0];
}

double computeDefectScore(const ContourFeatures& features,
                          double contrast,
                          double minContrast) {
    const double contrastScore = clamp01(contrast / std::max(1.0, minContrast * 6.0));
    const double shapeScore = clamp01(
        0.35 * clamp01((features.aspectRatio - 1.0) / 8.0) +
        0.25 * features.fillRatio +
        0.20 * features.solidity +
        0.20 * (1.0 - features.edgeDistance));
    const double sizeScore = clamp01(std::log1p(features.area) / std::log(50000.0));
    return clamp01(0.55 * contrastScore + 0.30 * shapeScore + 0.15 * sizeScore);
}

} // namespace cvdi::alg
