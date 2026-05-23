#pragma once

#include "cvdi/DefectInspector.hpp"

#include <QFutureWatcher>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QUrl>

struct InspectionJobResult {
    bool ok = false;
    QString status;
    QString inputPath;
    QString profile;
    QString backend;
    QString outputPath;
    int defectCount = 0;
    int elapsedMs = 0;
    double throughput = 0.0;
    QStringList defectRows;
    cvdi::InspectionResult result;
};

class InspectionController : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString inputPath READ inputPath WRITE setInputPath NOTIFY inputPathChanged)
    Q_PROPERTY(QString outputPath READ outputPath NOTIFY outputPathChanged)
    Q_PROPERTY(QString profile READ profile WRITE setProfile NOTIFY profileChanged)
    Q_PROPERTY(QString backend READ backend WRITE setBackend NOTIFY backendChanged)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)
    Q_PROPERTY(QString buildInfo READ buildInfo CONSTANT)
    Q_PROPERTY(int defectCount READ defectCount NOTIFY resultChanged)
    Q_PROPERTY(QString defectSummary READ defectSummary NOTIFY resultChanged)
    Q_PROPERTY(double throughput READ throughput NOTIFY resultChanged)
    Q_PROPERTY(QStringList defectRows READ defectRows NOTIFY resultChanged)
    Q_PROPERTY(QStringList historyRows READ historyRows NOTIFY historyChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)

public:
    explicit InspectionController(QObject* parent = nullptr);
    ~InspectionController() override {
        if (inspectionWatcher_.isRunning()) {
            inspectionWatcher_.waitForFinished();
        }
    }

    QString inputPath() const;
    void setInputPath(const QString& path);

    QString outputPath() const;
    QString profile() const;
    void setProfile(const QString& profile);
    QString backend() const;
    void setBackend(const QString& backend);
    QString status() const;
    QString buildInfo() const;
    int defectCount() const;
    double throughput() const;
    QStringList defectRows() const;
    QStringList historyRows() const;
    bool busy() const;

    Q_INVOKABLE void inspect();
    Q_INVOKABLE void inspectUrl(const QUrl& url);
    Q_INVOKABLE QString defectSummary() const;

signals:
    void inputPathChanged();
    void outputPathChanged();
    void profileChanged();
    void backendChanged();
    void statusChanged();
    void resultChanged();
    void historyChanged();
    void busyChanged();

private:
    void setStatus(const QString& status);
    void setBusy(bool busy);
    void handleInspectionFinished();

    QString inputPath_;
    QString outputPath_;
    QString profile_ = "balanced";
    QString backend_ = "opencv";
    QString status_ = "Ready";
    int defectCount_ = 0;
    double throughput_ = 0.0;
    QStringList defectRows_;
    QStringList historyRows_;
    bool busy_ = false;
    cvdi::InspectionResult lastResult_;
    QFutureWatcher<InspectionJobResult> inspectionWatcher_;
};
