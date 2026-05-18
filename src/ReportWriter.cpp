#include "cvdi/ReportWriter.hpp"

#include <fstream>
#include <iomanip>
#include <stdexcept>

namespace cvdi {
namespace {

std::string escapeCsv(const std::string& value) {
    bool needsQuotes = value.find_first_of(",\"\n\r") != std::string::npos;
    if (!needsQuotes) {
        return value;
    }

    std::string escaped = "\"";
    for (char ch : value) {
        if (ch == '"') {
            escaped += "\"\"";
        } else {
            escaped += ch;
        }
    }
    escaped += "\"";
    return escaped;
}

std::string escapeJson(const std::string& value) {
    std::string escaped;
    for (char ch : value) {
        switch (ch) {
        case '\\':
            escaped += "\\\\";
            break;
        case '"':
            escaped += "\\\"";
            break;
        case '\n':
            escaped += "\\n";
            break;
        case '\r':
            escaped += "\\r";
            break;
        case '\t':
            escaped += "\\t";
            break;
        default:
            escaped += ch;
            break;
        }
    }
    return escaped;
}

} // namespace

void ReportWriter::writeCsv(const std::filesystem::path& reportPath,
                            const std::vector<InspectionResult>& results) {
    std::filesystem::create_directories(reportPath.parent_path());
    std::ofstream out(reportPath);
    if (!out) {
        throw std::runtime_error("Failed to open CSV report: " + reportPath.string());
    }

    out << "image,width,height,defect_id,type,x,y,w,h,centroid_x,centroid_y,"
        << "area,contrast,aspect_ratio,fill_ratio,circularity,solidity,edge_distance,score\n";
    out << std::fixed << std::setprecision(3);

    for (const auto& result : results) {
        for (std::size_t i = 0; i < result.defects.size(); ++i) {
            const auto& defect = result.defects[i];
            out << escapeCsv(result.imagePath.string()) << ','
                << result.width << ','
                << result.height << ','
                << i + 1 << ','
                << toString(defect.type) << ','
                << defect.boundingBox.x << ','
                << defect.boundingBox.y << ','
                << defect.boundingBox.width << ','
                << defect.boundingBox.height << ','
                << defect.centroid.x << ','
                << defect.centroid.y << ','
                << defect.area << ','
                << defect.contrast << ','
                << defect.aspectRatio << ','
                << defect.fillRatio << ','
                << defect.circularity << ','
                << defect.solidity << ','
                << defect.edgeDistance << ','
                << defect.score << '\n';
        }
    }
}

void ReportWriter::writeJson(const std::filesystem::path& reportPath,
                             const std::vector<InspectionResult>& results) {
    std::filesystem::create_directories(reportPath.parent_path());
    std::ofstream out(reportPath);
    if (!out) {
        throw std::runtime_error("Failed to open JSON report: " + reportPath.string());
    }

    out << std::fixed << std::setprecision(3);
    out << "{\n  \"images\": [\n";
    for (std::size_t r = 0; r < results.size(); ++r) {
        const auto& result = results[r];
        out << "    {\n"
            << "      \"image\": \"" << escapeJson(result.imagePath.string()) << "\",\n"
            << "      \"width\": " << result.width << ",\n"
            << "      \"height\": " << result.height << ",\n"
            << "      \"defect_count\": " << result.defects.size() << ",\n"
            << "      \"defects\": [\n";

        for (std::size_t i = 0; i < result.defects.size(); ++i) {
            const auto& defect = result.defects[i];
            out << "        {\n"
                << "          \"id\": " << i + 1 << ",\n"
                << "          \"type\": \"" << toString(defect.type) << "\",\n"
                << "          \"bbox\": {\"x\": " << defect.boundingBox.x
                << ", \"y\": " << defect.boundingBox.y
                << ", \"w\": " << defect.boundingBox.width
                << ", \"h\": " << defect.boundingBox.height << "},\n"
                << "          \"centroid\": {\"x\": " << defect.centroid.x
                << ", \"y\": " << defect.centroid.y << "},\n"
                << "          \"area\": " << defect.area << ",\n"
                << "          \"contrast\": " << defect.contrast << ",\n"
                << "          \"features\": {"
                << "\"aspect_ratio\": " << defect.aspectRatio
                << ", \"fill_ratio\": " << defect.fillRatio
                << ", \"circularity\": " << defect.circularity
                << ", \"solidity\": " << defect.solidity
                << ", \"edge_distance\": " << defect.edgeDistance << "},\n"
                << "          \"score\": " << defect.score << "\n"
                << "        }";
            if (i + 1 < result.defects.size()) {
                out << ',';
            }
            out << '\n';
        }

        out << "      ]\n"
            << "    }";
        if (r + 1 < results.size()) {
            out << ',';
        }
        out << '\n';
    }
    out << "  ]\n}\n";
}

} // namespace cvdi
