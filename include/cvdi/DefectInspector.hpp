#pragma once

#include <opencv2/core.hpp>

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace cvdi {

class VisionBackend;

enum class DefectType {
    Scratch,
    Spot,
    EdgeChip,
    Unknown
};

struct Defect {
    DefectType type = DefectType::Unknown;
    cv::Rect boundingBox;
    cv::Point2d centroid;
    double area = 0.0;
    double contrast = 0.0;
    double aspectRatio = 0.0;
    double fillRatio = 0.0;
    double circularity = 0.0;
    double solidity = 0.0;
    double edgeDistance = 0.0;
    double score = 0.0;
};

struct InspectorConfig {
    double minArea = 40.0;
    double maxAreaRatio = 0.20;
    int blurKernel = 5;
    int backgroundKernel = 41;
    int morphologyKernel = 3;
    double minContrast = 12.0;
    bool debug = false;
    std::filesystem::path debugDir;
};

struct InspectionResult {
    std::filesystem::path imagePath;
    int width = 0;
    int height = 0;
    std::vector<Defect> defects;
    cv::Mat annotatedImage;
};

enum class VisionBackendKind {
    OpenCv,
    Halcon
};

VisionBackendKind visionBackendKindFromString(const std::string& value);
std::string toString(VisionBackendKind backendKind);

class DefectInspector {
public:
    explicit DefectInspector(InspectorConfig config = {});
    DefectInspector(InspectorConfig config, VisionBackendKind backendKind);
    ~DefectInspector();

    InspectionResult inspectFile(const std::filesystem::path& imagePath) const;
    InspectionResult inspectImage(const cv::Mat& image, const std::filesystem::path& imagePath = {}) const;

private:
    InspectorConfig config_;
    std::unique_ptr<VisionBackend> backend_;
};

std::string toString(DefectType type);

} // namespace cvdi
