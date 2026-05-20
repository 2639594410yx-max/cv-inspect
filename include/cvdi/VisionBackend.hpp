#pragma once

#include "cvdi/DefectInspector.hpp"

#include <memory>

namespace cvdi {

class VisionBackend {
public:
    virtual ~VisionBackend() = default;

    virtual InspectionResult inspectFile(const std::filesystem::path& imagePath) const = 0;
    virtual InspectionResult inspectImage(const cv::Mat& image,
                                          const std::filesystem::path& imagePath = {}) const = 0;
};

std::unique_ptr<VisionBackend> createOpenCvVisionBackend(InspectorConfig config);

} // namespace cvdi
