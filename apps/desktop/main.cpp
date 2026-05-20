#include "InspectionController.hpp"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);
    app.setOrganizationName("ResumeProjects");
    app.setApplicationName("CV Inspect");

    InspectionController controller;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("inspectionController", &controller);
    engine.loadFromModule("CvDefectInspector", "Main");

    if (engine.rootObjects().isEmpty()) {
        return 1;
    }
    return app.exec();
}
