#pragma once

#include "cvdi/DefectInspector.hpp"

#include <filesystem>
#include <vector>

namespace cvdi {

class ReportWriter {
public:
    static void writeCsv(const std::filesystem::path& reportPath,
                         const std::vector<InspectionResult>& results);

    static void writeJson(const std::filesystem::path& reportPath,
                          const std::vector<InspectionResult>& results);
};

} // namespace cvdi
