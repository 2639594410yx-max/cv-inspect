#include "cvdi/DefectInspector.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct GroundTruthBox {
    std::filesystem::path image;
    cvdi::DefectType type = cvdi::DefectType::Unknown;
    cv::Rect box;
    bool matched = false;
};

struct Options {
    std::filesystem::path imagesDir;
    std::filesystem::path annotations;
    double iouThreshold = 0.35;
};

cvdi::DefectType parseType(const std::string& value) {
    if (value == "scratch") {
        return cvdi::DefectType::Scratch;
    }
    if (value == "spot") {
        return cvdi::DefectType::Spot;
    }
    if (value == "edge_chip") {
        return cvdi::DefectType::EdgeChip;
    }
    return cvdi::DefectType::Unknown;
}

Options parseArgs(int argc, char** argv) {
    Options options;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        auto requireValue = [&](const std::string& name) -> std::string {
            if (i + 1 >= argc) {
                throw std::runtime_error("Missing value for " + name);
            }
            return argv[++i];
        };

        if (arg == "--images") {
            options.imagesDir = requireValue(arg);
        } else if (arg == "--annotations") {
            options.annotations = requireValue(arg);
        } else if (arg == "--iou") {
            options.iouThreshold = std::stod(requireValue(arg));
        } else {
            throw std::runtime_error("Unknown argument: " + arg);
        }
    }

    if (options.imagesDir.empty() || options.annotations.empty()) {
        throw std::runtime_error("Usage: evaluate_defects --images <dir> --annotations <csv> [--iou 0.35]");
    }
    return options;
}

std::vector<std::string> splitCsvLine(const std::string& line) {
    std::vector<std::string> fields;
    std::string field;
    std::istringstream input(line);
    while (std::getline(input, field, ',')) {
        fields.push_back(field);
    }
    return fields;
}

std::vector<GroundTruthBox> loadAnnotations(const std::filesystem::path& path) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("Failed to open annotations: " + path.string());
    }

    std::vector<GroundTruthBox> boxes;
    std::string line;
    std::getline(in, line);
    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        const auto fields = splitCsvLine(line);
        if (fields.size() < 6) {
            continue;
        }
        GroundTruthBox box;
        box.image = fields[0];
        box.type = parseType(fields[1]);
        box.box = {
            std::stoi(fields[2]),
            std::stoi(fields[3]),
            std::stoi(fields[4]),
            std::stoi(fields[5])
        };
        boxes.push_back(box);
    }
    return boxes;
}

double iou(const cv::Rect& a, const cv::Rect& b) {
    const cv::Rect intersection = a & b;
    const double intersectionArea = static_cast<double>(intersection.area());
    const double unionArea = static_cast<double>(a.area() + b.area()) - intersectionArea;
    if (unionArea <= 0.0) {
        return 0.0;
    }
    return intersectionArea / unionArea;
}

std::vector<std::filesystem::path> uniqueImages(const std::vector<GroundTruthBox>& annotations) {
    std::vector<std::filesystem::path> images;
    for (const auto& box : annotations) {
        if (std::find(images.begin(), images.end(), box.image) == images.end()) {
            images.push_back(box.image);
        }
    }
    std::sort(images.begin(), images.end());
    return images;
}

} // namespace

int main(int argc, char** argv) {
    try {
        const Options options = parseArgs(argc, argv);
        auto annotations = loadAnnotations(options.annotations);

        cvdi::DefectInspector inspector;
        int truePositive = 0;
        int falsePositive = 0;

        for (const auto& imageName : uniqueImages(annotations)) {
            const auto imagePath = options.imagesDir / imageName;
            const auto result = inspector.inspectFile(imagePath);

            for (const auto& defect : result.defects) {
                double bestIou = 0.0;
                GroundTruthBox* bestBox = nullptr;
                for (auto& gt : annotations) {
                    if (gt.matched || gt.image != imageName || gt.type != defect.type) {
                        continue;
                    }
                    const double overlap = iou(gt.box, defect.boundingBox);
                    if (overlap > bestIou) {
                        bestIou = overlap;
                        bestBox = &gt;
                    }
                }

                if (bestBox && bestIou >= options.iouThreshold) {
                    bestBox->matched = true;
                    ++truePositive;
                } else {
                    ++falsePositive;
                }
            }
        }

        const int falseNegative = static_cast<int>(
            std::count_if(annotations.begin(), annotations.end(), [](const GroundTruthBox& box) {
                return !box.matched;
            }));

        const double precision = truePositive + falsePositive == 0
            ? 0.0
            : static_cast<double>(truePositive) / static_cast<double>(truePositive + falsePositive);
        const double recall = truePositive + falseNegative == 0
            ? 0.0
            : static_cast<double>(truePositive) / static_cast<double>(truePositive + falseNegative);
        const double f1 = precision + recall == 0.0
            ? 0.0
            : 2.0 * precision * recall / (precision + recall);

        std::cout << std::fixed << std::setprecision(4)
                  << "tp=" << truePositive << '\n'
                  << "fp=" << falsePositive << '\n'
                  << "fn=" << falseNegative << '\n'
                  << "precision=" << precision << '\n'
                  << "recall=" << recall << '\n'
                  << "f1=" << f1 << '\n';
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "error: " << ex.what() << '\n';
        return 1;
    }
}
