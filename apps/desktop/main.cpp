#include "InspectionController.hpp"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QTimer>

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);
    app.setOrganizationName("ResumeProjects");
    app.setApplicationName("CV Inspect");

    InspectionController controller;
    const bool demoMode = app.arguments().contains("--demo");

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("inspectionController", &controller);
    engine.loadFromModule("CvDefectInspector", "Main");

    if (engine.rootObjects().isEmpty()) {
        return 1;
    }
    if (demoMode) {
        QTimer::singleShot(250, &controller, [&controller]() {
            controller.setInputPath("samples/sample_1.png");
            controller.inspect();
        });
    }
    return app.exec();
}
