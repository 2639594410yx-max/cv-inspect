#pragma once

#include "cvdi/DefectInspector.hpp"

#include <string>
#include <vector>

namespace cvdi {

struct InspectionProfile {
    std::string name;
    std::string description;
    InspectorConfig config;
};

const InspectionProfile& profileByName(const std::string& name);
std::vector<InspectionProfile> builtInProfiles();

} // namespace cvdi
