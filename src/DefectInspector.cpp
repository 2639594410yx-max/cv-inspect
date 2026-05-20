#include "cvdi/DefectInspector.hpp"

#include "cvdi/HalconBackend.hpp"
#include "cvdi/VisionBackend.hpp"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <utility>

namespace cvdi {

DefectInspector::DefectInspector(InspectorConfig config)
    : DefectInspector(std::move(config), VisionBackendKind::OpenCv) {
}

DefectInspector::DefectInspector(InspectorConfig config, VisionBackendKind backendKind)
    : config_(std::move(config)) {
    switch (backendKind) {
    case VisionBackendKind::OpenCv:
        backend_ = createOpenCvVisionBackend(config_);
        break;
    case VisionBackendKind::Halcon:
        backend_ = createHalconVisionBackend(config_);
        break;
    }

    if (!backend_) {
        throw std::runtime_error("Failed to create vision backend");
    }
}

DefectInspector::~DefectInspector() = default;

InspectionResult DefectInspector::inspectFile(const std::filesystem::path& imagePath) const {
    return backend_->inspectFile(imagePath);
}

InspectionResult DefectInspector::inspectImage(const cv::Mat& image,
                                               const std::filesystem::path& imagePath) const {
    return backend_->inspectImage(image, imagePath);
}

std::string toString(DefectType type) {
    switch (type) {
    case DefectType::Scratch:
        return "scratch";
    case DefectType::Spot:
        return "spot";
    case DefectType::EdgeChip:
        return "edge_chip";
    case DefectType::Unknown:
        return "unknown";
    }
    return "unknown";
}

VisionBackendKind visionBackendKindFromString(const std::string& value) {
    std::string normalized = value;
    std::transform(normalized.begin(), normalized.end(), normalized.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });

    if (normalized == "opencv" || normalized == "cv") {
        return VisionBackendKind::OpenCv;
    }
    if (normalized == "halcon") {
        return VisionBackendKind::Halcon;
    }
    throw std::runtime_error("Unknown vision backend: " + value + " (expected opencv or halcon)");
}

std::string toString(VisionBackendKind backendKind) {
    switch (backendKind) {
    case VisionBackendKind::OpenCv:
        return "opencv";
    case VisionBackendKind::Halcon:
        return "halcon";
    }
    return "opencv";
}

} // namespace cvdi
