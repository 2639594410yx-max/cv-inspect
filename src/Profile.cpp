#include "cvdi/Profile.hpp"

#include <stdexcept>
#include <utility>

namespace cvdi {
namespace {

InspectionProfile makeProfile(std::string name,
                              std::string description,
                              double minArea,
                              double minContrast,
                              int blurKernel,
                              int backgroundKernel) {
    InspectorConfig config;
    config.minArea = minArea;
    config.minContrast = minContrast;
    config.blurKernel = blurKernel;
    config.backgroundKernel = backgroundKernel;
    return {std::move(name), std::move(description), config};
}

const std::vector<InspectionProfile>& profiles() {
    static const std::vector<InspectionProfile> data = {
        makeProfile("sensitive", "Small defects, lower contrast threshold", 22.0, 8.0, 3, 35),
        makeProfile("balanced", "Default production balance", 40.0, 12.0, 5, 41),
        makeProfile("strict", "High-confidence defects only", 85.0, 20.0, 5, 51),
    };
    return data;
}

} // namespace

const InspectionProfile& profileByName(const std::string& name) {
    for (const auto& profile : profiles()) {
        if (profile.name == name) {
            return profile;
        }
    }
    throw std::runtime_error("Unknown inspection profile: " + name);
}

std::vector<InspectionProfile> builtInProfiles() {
    return profiles();
}

} // namespace cvdi
