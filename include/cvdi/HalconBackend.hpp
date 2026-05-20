#pragma once

#include "cvdi/VisionBackend.hpp"

namespace cvdi {

std::unique_ptr<VisionBackend> createHalconVisionBackend(InspectorConfig config);

} // namespace cvdi
