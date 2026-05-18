#pragma once

#include <opencv2/core.hpp>

#include <vector>

namespace cvdi::alg {

struct ContourFeatures {
    cv::Rect boundingBox;
    cv::Point2d centroid;
    double area = 0.0;
    double perimeter = 0.0;
    double aspectRatio = 0.0;
    double fillRatio = 0.0;
    double circularity = 0.0;
    double solidity = 0.0;
    double edgeDistance = 0.0;
};

ContourFeatures computeContourFeatures(const std::vector<cv::Point>& contour,
                                       const cv::Size& imageSize);

double computeLocalContrast(const cv::Mat& gray,
                            const std::vector<cv::Point>& contour,
                            const cv::Rect& boundingBox);

double computeDefectScore(const ContourFeatures& features,
                          double contrast,
                          double minContrast);

} // namespace cvdi::alg
