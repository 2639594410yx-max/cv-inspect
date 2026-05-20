#include "JobConfig.hpp"

#include "cvdi/DefectInspector.hpp"
#include "cvdi/Logger.hpp"
#include "cvdi/ReportWriter.hpp"
#include "cvdi/Version.hpp"

#include <opencv2/imgcodecs.hpp>

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

bool isSupportedImage(const std::filesystem::path& path) {
    std::string ext = path.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return ext == ".jpg" || ext == ".jpeg" || ext == ".png" || ext == ".bmp" ||
           ext == ".tif" || ext == ".tiff";
}

std::vector<std::filesystem::path> collectImages(const std::filesystem::path& input, bool recursive) {
    std::vector<std::filesystem::path> images;
    if (std::filesystem::is_regular_file(input)) {
        images.push_back(input);
        return images;
    }

    if (recursive) {
        for (const auto& entry : std::filesystem::recursive_directory_iterator(input)) {
            if (entry.is_regular_file() && isSupportedImage(entry.path())) {
                images.push_back(entry.path());
            }
        }
    } else {
        for (const auto& entry : std::filesystem::directory_iterator(input)) {
            if (entry.is_regular_file() && isSupportedImage(entry.path())) {
                images.push_back(entry.path());
            }
        }
    }
    std::sort(images.begin(), images.end());
    return images;
}

void applyProfile(cvdi::InspectorConfig& config, const std::string& profile) {
    if (profile == "sensitive") {
        config.minArea = 22.0;
        config.minContrast = 8.0;
        config.blurKernel = 3;
        config.backgroundKernel = 35;
    } else if (profile == "strict") {
        config.minArea = 85.0;
        config.minContrast = 20.0;
        config.blurKernel = 5;
        config.backgroundKernel = 51;
    }
}

cvdi::LogLevel parseLogLevel(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    if (value == "debug") {
        return cvdi::LogLevel::Debug;
    }
    if (value == "warning" || value == "warn") {
        return cvdi::LogLevel::Warning;
    }
    if (value == "error") {
        return cvdi::LogLevel::Error;
    }
    return cvdi::LogLevel::Info;
}

cvdi::LoggerOptions makeLoggerOptions(const SimpleJsonConfig& job) {
    cvdi::LoggerOptions options;
    options.logPath = job.stringValue("log_file", "workplace/reports/run_inspection_job.log");
    options.component = job.stringValue("name", "inspection-job");
    options.minLevel = parseLogLevel(job.stringValue("log_level", "info"));
    options.maxFileBytes = static_cast<std::uintmax_t>(
        std::max(0.0, job.numberValue("log_max_bytes", 1024.0 * 1024.0)));
    options.consoleEnabled = job.boolValue("log_console", true);
    return options;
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

void writeManifest(const std::filesystem::path& path,
                   const SimpleJsonConfig& job,
                   const std::filesystem::path& input,
                   const std::filesystem::path& output,
                   const std::string& profile,
                   const std::string& backend,
                   std::size_t imageCount,
                   std::size_t defectCount,
                   long long elapsedMs) {
    if (!path.parent_path().empty()) {
        std::filesystem::create_directories(path.parent_path());
    }
    std::ofstream out(path);
    if (!out) {
        throw std::runtime_error("Failed to write manifest: " + path.string());
    }

    out << "{\n"
        << "  \"project\": \"cv-inspect\",\n"
        << "  \"version\": \"" << escapeJson(cvdi::kProjectVersion) << "\",\n"
        << "  \"git_sha\": \"" << escapeJson(cvdi::kGitSha) << "\",\n"
        << "  \"job\": \"" << escapeJson(job.stringValue("name", "inspection-job")) << "\",\n"
        << "  \"input\": \"" << escapeJson(input.string()) << "\",\n"
        << "  \"output\": \"" << escapeJson(output.string()) << "\",\n"
        << "  \"profile\": \"" << escapeJson(profile) << "\",\n"
        << "  \"backend\": \"" << escapeJson(backend) << "\",\n"
        << "  \"images\": " << imageCount << ",\n"
        << "  \"defects\": " << defectCount << ",\n"
        << "  \"elapsed_ms\": " << elapsedMs << "\n"
        << "}\n";
}

} // namespace

int main(int argc, char** argv) {
    try {
        if (argc < 3 || std::string(argv[1]) != "--job") {
            throw std::runtime_error("Usage: run_inspection_job --job <job.json>");
        }

        SimpleJsonConfig job(argv[2]);
        const std::filesystem::path input = job.stringValue("input", "samples");
        const std::filesystem::path output = job.stringValue("output", "workplace/artifacts/job_output");
        const std::string profile = job.stringValue("profile", "balanced");
        const std::string backend = job.stringValue("backend", "opencv");
        const bool recursive = job.boolValue("recursive", true);
        const bool debug = job.boolValue("debug", false);
        const std::filesystem::path manifest =
            job.stringValue("manifest_file", (output / "manifest.json").string());
        cvdi::Logger logger(makeLoggerOptions(job));

        std::filesystem::create_directories(output);
        logger.info("Starting inspection job: " + job.stringValue("name", "inspection-job"));
        logger.debug("Input=" + input.string() + ", output=" + output.string() + ", profile=" + profile +
                     ", backend=" + backend);

        cvdi::InspectorConfig config;
        applyProfile(config, profile);
        const cvdi::VisionBackendKind backendKind = cvdi::visionBackendKindFromString(backend);
        config.debug = debug;
        config.debugDir = output / "debug";

        cvdi::DefectInspector inspector(config, backendKind);
        std::vector<cvdi::InspectionResult> results;
        const auto started = std::chrono::steady_clock::now();

        for (const auto& image : collectImages(input, recursive)) {
            logger.info("Inspecting " + image.string());
            auto result = inspector.inspectFile(image);
            const auto annotated = output / (image.stem().string() + "_annotated.png");
            cv::imwrite(annotated.string(), result.annotatedImage);
            results.push_back(std::move(result));
        }

        cvdi::ReportWriter::writeCsv(output / "defects.csv", results);
        cvdi::ReportWriter::writeJson(output / "defects.json", results);
        logger.info("Reports written to " + output.string());

        const auto finished = std::chrono::steady_clock::now();
        const auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(finished - started).count();
        std::size_t defects = 0;
        for (const auto& result : results) {
            defects += result.defects.size();
        }
        writeManifest(manifest, job, input, output, profile, cvdi::toString(backendKind),
                      results.size(), defects, elapsedMs);
        logger.info("Manifest written to " + manifest.string());

        std::cout << "job=" << job.stringValue("name", "inspection-job") << '\n'
                  << "profile=" << profile << '\n'
                  << "backend=" << cvdi::toString(backendKind) << '\n'
                  << "images=" << results.size() << '\n'
                  << "defects=" << defects << '\n'
                  << "elapsed_ms=" << elapsedMs << '\n'
                  << "output=" << output.string() << '\n';
        return 0;
    } catch (const std::exception& ex) {
        cvdi::Logger logger("workplace/reports/run_inspection_job.log");
        logger.error(ex.what());
        return 1;
    }
}
