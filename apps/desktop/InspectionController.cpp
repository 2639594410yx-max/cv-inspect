#include "InspectionController.hpp"

#include "cvdi/Profile.hpp"
#include "cvdi/ReportWriter.hpp"
#include "cvdi/Version.hpp"

#include <opencv2/imgcodecs.hpp>

#include <QDir>
#include <QDateTime>
#include <QFileInfo>
#include <QStandardPaths>
#include <QtConcurrent>

#include <chrono>
#include <filesystem>
#include <sstream>
#include <unordered_map>

InspectionController::InspectionController(QObject* parent)
    : QObject(parent) {
    connect(&inspectionWatcher_, &QFutureWatcher<InspectionJobResult>::finished,
            this, &InspectionController::handleInspectionFinished);
}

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

QString InspectionController::backend() const {
    return backend_;
}

void InspectionController::setBackend(const QString& backend) {
    if (backend_ == backend) {
        return;
    }
    backend_ = backend;
    emit backendChanged();
}

QString InspectionController::status() const {
    return status_;
}

QString InspectionController::buildInfo() const {
    return QString("v%1 @ %2").arg(cvdi::kProjectVersion, cvdi::kGitSha);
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

QStringList InspectionController::historyRows() const {
    return historyRows_;
}

bool InspectionController::busy() const {
    return busy_;
}

void InspectionController::inspectUrl(const QUrl& url) {
    setInputPath(url.toLocalFile());
    inspect();
}

void InspectionController::inspect() {
    if (busy_) {
        return;
    }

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
    setStatus("Inspection running...");

    const QString inputPath = inputInfo.absoluteFilePath();
    const QString baseName = inputInfo.completeBaseName();
    const QString profile = profile_;
    const QString backend = backend_;
    const QString outputRoot = QDir::currentPath() + "/output_qml";

    inspectionWatcher_.setFuture(QtConcurrent::run([inputPath, baseName, profile, backend, outputRoot]() {
        InspectionJobResult job;
        const auto started = std::chrono::steady_clock::now();

        try {
            cvdi::InspectorConfig config = cvdi::profileByName(profile.toStdString()).config;
            config.debug = true;
            config.debugDir = std::filesystem::path("output_qml") / "debug";

            const cvdi::VisionBackendKind backendKind = cvdi::visionBackendKindFromString(backend.toStdString());
            cvdi::DefectInspector inspector(config, backendKind);
            job.result = inspector.inspectFile(inputPath.toStdString());

            QDir outputDir(outputRoot);
            outputDir.mkpath(".");
            const QString annotatedPath = outputDir.absoluteFilePath(baseName + "_annotated.png");
            cv::imwrite(annotatedPath.toStdString(), job.result.annotatedImage);

            cvdi::ReportWriter::writeCsv((outputDir.absolutePath() + "/defects.csv").toStdString(), {job.result});
            cvdi::ReportWriter::writeJson((outputDir.absolutePath() + "/defects.json").toStdString(), {job.result});

            const auto finished = std::chrono::steady_clock::now();
            const auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(finished - started).count();

            job.ok = true;
            job.inputPath = inputPath;
            job.profile = profile;
            job.backend = QString::fromStdString(cvdi::toString(backendKind));
            job.outputPath = QUrl::fromLocalFile(annotatedPath).toString();
            job.defectCount = static_cast<int>(job.result.defects.size());
            job.elapsedMs = static_cast<int>(elapsedMs);
            job.throughput = 1000.0 / std::max(1LL, elapsedMs);
            for (std::size_t i = 0; i < job.result.defects.size(); ++i) {
                const auto& defect = job.result.defects[i];
                job.defectRows.append(QString("#%1  %2  score %3%  AR %4  C %5  S %6")
                                           .arg(static_cast<int>(i + 1))
                                           .arg(QString::fromStdString(cvdi::toString(defect.type)))
                                           .arg(defect.score * 100.0, 0, 'f', 0)
                                           .arg(defect.aspectRatio, 0, 'f', 2)
                                           .arg(defect.circularity, 0, 'f', 2)
                                           .arg(defect.solidity, 0, 'f', 2));
            }
            job.status = QString("%1 backend detected %2 defects in %3 ms.")
                             .arg(job.backend)
                             .arg(job.defectCount)
                             .arg(elapsedMs);
        } catch (const std::exception& ex) {
            job.status = QString("Inspection failed: %1").arg(ex.what());
        }

        return job;
    }));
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

void InspectionController::handleInspectionFinished() {
    const InspectionJobResult job = inspectionWatcher_.result();
    if (job.ok) {
        outputPath_ = job.outputPath;
        defectCount_ = job.defectCount;
        throughput_ = job.throughput;
        defectRows_ = job.defectRows;
        lastResult_ = job.result;
        emit outputPathChanged();
        emit resultChanged();

        historyRows_.prepend(QString("%1 | %2 | %3 defects | %4 ms | %5")
                                 .arg(QDateTime::currentDateTime().toString("HH:mm:ss"))
                                 .arg(job.profile + "/" + job.backend)
                                 .arg(job.defectCount)
                                 .arg(job.elapsedMs)
                                 .arg(QFileInfo(job.inputPath).fileName()));
        while (historyRows_.size() > 6) {
            historyRows_.removeLast();
        }
        emit historyChanged();
    }

    setStatus(job.status);
    setBusy(false);
}
