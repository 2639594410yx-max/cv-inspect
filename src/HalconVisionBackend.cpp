#include "cvdi/HalconBackend.hpp"

#include <stdexcept>

namespace cvdi {

std::unique_ptr<VisionBackend> createHalconVisionBackend(InspectorConfig) {
#if CVDI_ENABLE_HALCON
    throw std::runtime_error(
        "HALCON backend was requested, but the SDK adapter is not implemented in this sample build yet.");
#else
    throw std::runtime_error(
        "HALCON backend was requested, but this build was configured with CVDI_ENABLE_HALCON=OFF.");
#endif
}

} // namespace cvdi
