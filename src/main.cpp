#include "cvdi/DefectInspector.hpp"
#include "cvdi/ReportWriter.hpp"
#include "cvdi/Version.hpp"

#include <opencv2/core/version.hpp>
#include <opencv2/imgcodecs.hpp>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

struct CliOptions {
    std::filesystem::path input;
    std::filesystem::path outputDir = "output";
    std::string profile = "balanced";
    double minArea = -1.0;
    double minContrast = -1.0;
    bool recursive = false;
    bool debug = false;
    bool doctor = false;
    bool version = false;
    bool help = false;
};

void printUsage() {
    std::cout
        << "cv-inspect\n\n"
        << "Usage:\n"
        << "  defect_inspector --input <image-or-dir> --output <dir> [options]\n\n"
        << "Options:\n"
        << "  --input <path>         Input image or directory.\n"
        << "  --output <dir>         Output directory. Default: output\n"
        << "  --profile <name>       sensitive, balanced, or strict. Default: balanced\n"
        << "  --min-area <pixels>    Override profile minimum region area.\n"
        << "  --min-contrast <val>   Override profile minimum local contrast.\n"
        << "  --recursive            Recursively scan input directories.\n"
        << "  --debug                Save intermediate images.\n"
        << "  --doctor               Validate workspace files and sample assets.\n"
        << "  --version              Show build version.\n"
        << "  --help                 Show this help message.\n";
}

CliOptions parseArgs(int argc, char** argv) {
    CliOptions options;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        auto requireValue = [&](const std::string& name) -> std::string {
            if (i + 1 >= argc) {
                throw std::runtime_error("Missing value for " + name);
            }
            return argv[++i];
        };

        if (arg == "--input") {
            options.input = requireValue(arg);
        } else if (arg == "--output") {
            options.outputDir = requireValue(arg);
        } else if (arg == "--profile") {
            options.profile = requireValue(arg);
        } else if (arg == "--min-area") {
            options.minArea = std::stod(requireValue(arg));
        } else if (arg == "--min-contrast") {
            options.minContrast = std::stod(requireValue(arg));
        } else if (arg == "--recursive") {
            options.recursive = true;
        } else if (arg == "--debug") {
            options.debug = true;
        } else if (arg == "--doctor") {
            options.doctor = true;
        } else if (arg == "--version") {
            options.version = true;
        } else if (arg == "--help" || arg == "-h") {
            options.help = true;
        } else {
            throw std::runtime_error("Unknown argument: " + arg);
        }
    }
    return options;
}

bool isSupportedImage(const std::filesystem::path& path) {
    const std::string ext = path.extension().string();
    return ext == ".jpg" || ext == ".jpeg" || ext == ".png" ||
           ext == ".bmp" || ext == ".tif" || ext == ".tiff" ||
           ext == ".JPG" || ext == ".JPEG" || ext == ".PNG" ||
           ext == ".BMP" || ext == ".TIF" || ext == ".TIFF";
}

std::vector<std::filesystem::path> collectImages(const std::filesystem::path& input, bool recursive) {
    std::vector<std::filesystem::path> images;
    if (std::filesystem::is_regular_file(input)) {
        if (!isSupportedImage(input)) {
            throw std::runtime_error("Unsupported image extension: " + input.string());
        }
        images.push_back(input);
        return images;
    }

    if (!std::filesystem::is_directory(input)) {
        throw std::runtime_error("Input does not exist: " + input.string());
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

std::string outputStem(const std::filesystem::path& input, const std::filesystem::path& imagePath) {
    if (std::filesystem::is_regular_file(input)) {
        return imagePath.stem().string();
    }

    std::filesystem::path relative = std::filesystem::relative(imagePath, input);
    relative.replace_extension();

    std::string stem = relative.string();
    std::replace(stem.begin(), stem.end(), '\\', '_');
    std::replace(stem.begin(), stem.end(), '/', '_');
    std::replace(stem.begin(), stem.end(), ':', '_');
    return stem;
}

void printSummary(const std::vector<cvdi::InspectionResult>& results, long long elapsedMs) {
    std::unordered_map<std::string, int> countsByType;
    std::size_t totalDefects = 0;
    for (const auto& result : results) {
        totalDefects += result.defects.size();
        for (const auto& defect : result.defects) {
            ++countsByType[cvdi::toString(defect.type)];
        }
    }

    std::cout << "\nSummary\n";
    std::cout << "  images: " << results.size() << '\n';
    std::cout << "  defects: " << totalDefects << '\n';
    std::cout << "  elapsed_ms: " << elapsedMs << '\n';
    if (!results.empty()) {
        const double fps = static_cast<double>(results.size()) / std::max(0.001, elapsedMs / 1000.0);
        std::cout << "  throughput: " << std::fixed << std::setprecision(2) << fps << " images/s\n";
    }
    for (const auto& [type, count] : countsByType) {
        std::cout << "  " << type << ": " << count << '\n';
    }
}

void applyProfile(cvdi::InspectorConfig& config, const std::string& profile) {
    if (profile == "sensitive") {
        config.minArea = 22.0;
        config.minContrast = 8.0;
        config.blurKernel = 3;
        config.backgroundKernel = 35;
    } else if (profile == "balanced") {
        config.minArea = 40.0;
        config.minContrast = 12.0;
        config.blurKernel = 5;
        config.backgroundKernel = 41;
    } else if (profile == "strict") {
        config.minArea = 85.0;
        config.minContrast = 20.0;
        config.blurKernel = 5;
        config.backgroundKernel = 51;
    } else {
        throw std::runtime_error("Unknown profile: " + profile);
    }
}

bool isReadableFile(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    return in.good();
}

int runDoctor() {
    struct Check {
        std::string name;
        bool passed = false;
        std::string detail;
    };

    std::vector<Check> checks;
    auto addPathCheck = [&](const std::string& name, const std::filesystem::path& path, bool expectDirectory) {
        const bool exists = expectDirectory ? std::filesystem::is_directory(path)
                                            : isReadableFile(path);
        checks.push_back({name, exists, path.string()});
    };

    addPathCheck("samples directory", "samples", true);
    addPathCheck("workspace config", "workplace/config/inspection_profiles.json", false);
    addPathCheck("sample inspection job", "workplace/jobs/sample_inspection.json", false);
    addPathCheck("sample evaluation job", "workplace/jobs/sample_evaluation.json", false);
    addPathCheck("reports directory", "workplace/reports", true);
    addPathCheck("artifacts directory", "workplace/artifacts", true);

    std::size_t sampleCount = 0;
    if (std::filesystem::is_directory("samples")) {
        sampleCount = collectImages("samples", false).size();
    }
    checks.push_back({"sample images", sampleCount >= 3, std::to_string(sampleCount) + " image(s)"});

    bool inspectionOk = false;
    std::string inspectionDetail;
    try {
        if (std::filesystem::exists("samples/sample_1.png")) {
            cvdi::InspectorConfig config;
            applyProfile(config, "balanced");
            cvdi::DefectInspector inspector(config);
            const auto result = inspector.inspectFile("samples/sample_1.png");
            inspectionOk = !result.annotatedImage.empty();
            inspectionDetail = std::to_string(result.defects.size()) + " defect(s)";
        } else {
            inspectionDetail = "samples/sample_1.png missing";
        }
    } catch (const std::exception& ex) {
        inspectionDetail = ex.what();
    }
    checks.push_back({"sample inspection", inspectionOk, inspectionDetail});

    std::cout << "cv-inspect doctor\n"
              << "version=" << cvdi::kProjectVersion << '\n'
              << "git_sha=" << cvdi::kGitSha << '\n'
              << "opencv=" << CV_VERSION << "\n\n";

    bool allPassed = true;
    for (const auto& check : checks) {
        std::cout << (check.passed ? "[ok] " : "[fail] ")
                  << check.name << " - " << check.detail << '\n';
        allPassed = allPassed && check.passed;
    }

    return allPassed ? 0 : 2;
}

} // namespace

int main(int argc, char** argv) {
    try {
        const CliOptions options = parseArgs(argc, argv);
        if (options.version) {
            std::cout << "cv-inspect " << cvdi::kProjectVersion
                      << " (" << cvdi::kGitSha << ")\n";
            return 0;
        }
        if (options.help) {
            printUsage();
            return 0;
        }
        if (options.doctor) {
            return runDoctor();
        }
        if (options.input.empty()) {
            printUsage();
            return 1;
        }

        std::filesystem::create_directories(options.outputDir);

        cvdi::InspectorConfig config;
        applyProfile(config, options.profile);
        if (options.minArea >= 0.0) {
            config.minArea = options.minArea;
        }
        if (options.minContrast >= 0.0) {
            config.minContrast = options.minContrast;
        }
        config.debug = options.debug;
        config.debugDir = options.outputDir / "debug";

        cvdi::DefectInspector inspector(config);
        std::vector<cvdi::InspectionResult> results;
        const auto imagePaths = collectImages(options.input, options.recursive);
        if (imagePaths.empty()) {
            throw std::runtime_error("No supported images found under: " + options.input.string());
        }

        const auto started = std::chrono::steady_clock::now();
        for (const auto& imagePath : imagePaths) {
            std::cout << "Inspecting " << imagePath.string() << '\n';
            auto result = inspector.inspectFile(imagePath);

            const auto annotatedPath = options.outputDir /
                (outputStem(options.input, imagePath) + "_annotated.png");
            cv::imwrite(annotatedPath.string(), result.annotatedImage);

            std::cout << "  defects: " << result.defects.size()
                      << " -> " << annotatedPath.string() << '\n';
            results.push_back(std::move(result));
        }

        cvdi::ReportWriter::writeCsv(options.outputDir / "defects.csv", results);
        cvdi::ReportWriter::writeJson(options.outputDir / "defects.json", results);

        const auto finished = std::chrono::steady_clock::now();
        const auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(finished - started).count();
        printSummary(results, elapsedMs);

        std::cout << "Reports written to " << options.outputDir.string() << '\n';
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "error: " << ex.what() << '\n';
        return 1;
    }
}
