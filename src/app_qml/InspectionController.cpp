#include "InspectionController.hpp"

#include "cvdi/ReportWriter.hpp"

#include <opencv2/imgcodecs.hpp>

#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>

#include <chrono>
#include <filesystem>
#include <sstream>
#include <unordered_map>

InspectionController::InspectionController(QObject* parent)
    : QObject(parent) {}

QString InspectionController::inputPath() const {
    return inputPath_;
}

void InspectionController::setInputPath(const QString& path) {
    if (inputPath_ == path) {
        return;
    }
    inputPath_ = path;
    emit inputPathChanged();
}

QString InspectionController::outputPath() const {
    return outputPath_;
}

QString InspectionController::profile() const {
    return profile_;
}

void InspectionController::setProfile(const QString& profile) {
    if (profile_ == profile) {
        return;
    }
    profile_ = profile;
    emit profileChanged();
}

QString InspectionController::status() const {
    return status_;
}

int InspectionController::defectCount() const {
    return defectCount_;
}

double InspectionController::throughput() const {
    return throughput_;
}

QStringList InspectionController::defectRows() const {
    return defectRows_;
}

bool InspectionController::busy() const {
    return busy_;
}

void InspectionController::inspectUrl(const QUrl& url) {
    setInputPath(url.toLocalFile());
    inspect();
}

void InspectionController::inspect() {
    if (inputPath_.isEmpty()) {
        setStatus("Select an image first.");
        return;
    }

    QFileInfo inputInfo(inputPath_);
    if (!inputInfo.exists() || !inputInfo.isFile()) {
        setStatus("Input image does not exist.");
        return;
    }

    setBusy(true);
    try {
        const auto started = std::chrono::steady_clock::now();

        cvdi::InspectorConfig config;
        if (profile_ == "sensitive") {
            config.minArea = 22.0;
            config.minContrast = 8.0;
            config.blurKernel = 3;
            config.backgroundKernel = 35;
        } else if (profile_ == "strict") {
            config.minArea = 85.0;
            config.minContrast = 20.0;
            config.blurKernel = 5;
            config.backgroundKernel = 51;
        }
        config.debug = true;
        config.debugDir = std::filesystem::path("output_qml") / "debug";
        cvdi::DefectInspector inspector(config);
        lastResult_ = inspector.inspectFile(inputInfo.absoluteFilePath().toStdString());

        QDir outputDir(QDir::currentPath() + "/output_qml");
        outputDir.mkpath(".");
        const QString annotatedPath = outputDir.absoluteFilePath(inputInfo.completeBaseName() + "_annotated.png");
        cv::imwrite(annotatedPath.toStdString(), lastResult_.annotatedImage);

        cvdi::ReportWriter::writeCsv((outputDir.absolutePath() + "/defects.csv").toStdString(), {lastResult_});
        cvdi::ReportWriter::writeJson((outputDir.absolutePath() + "/defects.json").toStdString(), {lastResult_});

        const auto finished = std::chrono::steady_clock::now();
        const auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(finished - started).count();

        outputPath_ = QUrl::fromLocalFile(annotatedPath).toString();
        defectCount_ = static_cast<int>(lastResult_.defects.size());
        throughput_ = 1000.0 / std::max(1LL, elapsedMs);
        defectRows_.clear();
        for (std::size_t i = 0; i < lastResult_.defects.size(); ++i) {
            const auto& defect = lastResult_.defects[i];
            defectRows_.append(QString("#%1  %2  score %3%  AR %4  C %5  S %6")
                                   .arg(static_cast<int>(i + 1))
                                   .arg(QString::fromStdString(cvdi::toString(defect.type)))
                                   .arg(defect.score * 100.0, 0, 'f', 0)
                                   .arg(defect.aspectRatio, 0, 'f', 2)
                                   .arg(defect.circularity, 0, 'f', 2)
                                   .arg(defect.solidity, 0, 'f', 2));
        }

        emit outputPathChanged();
        emit resultChanged();
        setStatus(QString("Detected %1 defects in %2 ms.").arg(defectCount_).arg(elapsedMs));
    } catch (const std::exception& ex) {
        setStatus(QString("Inspection failed: %1").arg(ex.what()));
    }
    setBusy(false);
}

QString InspectionController::defectSummary() const {
    if (lastResult_.defects.empty()) {
        return "No defects detected.";
    }

    std::unordered_map<std::string, int> counts;
    for (const auto& defect : lastResult_.defects) {
        ++counts[cvdi::toString(defect.type)];
    }

    std::ostringstream summary;
    bool first = true;
    for (const auto& [type, count] : counts) {
        if (!first) {
            summary << " | ";
        }
        summary << type << ": " << count;
        first = false;
    }
    return QString::fromStdString(summary.str());
}

void InspectionController::setStatus(const QString& status) {
    if (status_ == status) {
        return;
    }
    status_ = status;
    emit statusChanged();
}

void InspectionController::setBusy(bool busy) {
    if (busy_ == busy) {
        return;
    }
    busy_ = busy;
    emit busyChanged();
}
