import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import "Components"

ApplicationWindow {
    id: window
    width: 1280
    height: 820
    minimumWidth: 1100
    minimumHeight: 700
    visible: true
    title: "CV Inspect"
    color: "#eef2f7"

    QtObject {
        id: theme
        readonly property color ink: "#172033"
        readonly property color muted: "#687386"
        readonly property color panel: "#ffffff"
        readonly property color line: "#d6dce8"
        readonly property color blue: "#2563eb"
        readonly property color cyan: "#0891b2"
        readonly property color green: "#15803d"
        readonly property color amber: "#b45309"
        readonly property color red: "#b91c1c"
        readonly property color rail: "#111827"
    }

    FileDialog {
        id: imageDialog
        title: "Select inspection image"
        nameFilters: ["Images (*.png *.jpg *.jpeg *.bmp *.tif *.tiff)"]
        onAccepted: inspectionController.inspectUrl(selectedFile)
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        Rectangle {
            Layout.preferredWidth: 76
            Layout.fillHeight: true
            color: theme.rail

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 12
                spacing: 12

                RailItem { label: "CV"; fill: theme.blue; textColor: "white" }
                RailItem { label: "ALG"; textColor: "#dbeafe" }
                RailItem { label: "RPT"; textColor: "#d1fae5" }

                Item { Layout.fillHeight: true }

                Label {
                    Layout.alignment: Qt.AlignHCenter
                    text: "0.1"
                    color: "#94a3b8"
                    font.pixelSize: 11
                }
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 84
                color: "#ffffff"
                border.color: theme.line

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 22
                    anchors.rightMargin: 22
                    spacing: 14

                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 2
                        Label {
                            text: "Industrial Defect Inspection Workbench"
                            color: theme.ink
                            font.pixelSize: 20
                            font.bold: true
                        }
                        Label {
                            text: "OpenCV morphology + contour features + explainable scoring"
                            color: theme.muted
                            font.pixelSize: 12
                        }
                    }

                    StatusPill {
                        label: "PROFILE"
                        value: inspectionController.profile
                        accent: theme.cyan
                        ink: theme.ink
                    }

                    StatusPill {
                        label: "STATE"
                        value: inspectionController.busy ? "running" : "ready"
                        accent: inspectionController.busy ? theme.amber : theme.green
                        ink: theme.ink
                    }

                    PrimaryButton {
                        text: "Open Image"
                        accent: theme.cyan
                        onClicked: imageDialog.open()
                    }

                    PrimaryButton {
                        text: "Run Inspection"
                        enabled: inspectionController.inputPath.length > 0 && !inspectionController.busy
                        accent: theme.blue
                        onClicked: inspectionController.inspect()
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.margins: 18
                spacing: 18

                ColumnLayout {
                    Layout.preferredWidth: 380
                    Layout.fillHeight: true
                    spacing: 14

                    AppPanel {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 168
                        panelColor: theme.panel
                        borderColor: theme.line

                        ColumnLayout {
                            anchors.fill: parent
                            anchors.margins: 16
                            spacing: 10

                            Label {
                                text: "Input"
                                color: theme.ink
                                font.pixelSize: 16
                                font.bold: true
                            }

                            ComboBox {
                                model: ["sensitive", "balanced", "strict"]
                                currentIndex: model.indexOf(inspectionController.profile)
                                Layout.fillWidth: true
                                onActivated: inspectionController.profile = currentText
                            }

                            Label {
                                text: inspectionController.inputPath.length > 0
                                      ? inspectionController.inputPath
                                      : "No image selected"
                                color: theme.muted
                                wrapMode: Text.WrapAnywhere
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                            }
                        }
                    }

                    AppPanel {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 250
                        panelColor: theme.panel
                        borderColor: theme.line

                        ColumnLayout {
                            anchors.fill: parent
                            anchors.margins: 16
                            spacing: 10

                            Label {
                                text: "Inspection Pipeline"
                                color: theme.ink
                                font.pixelSize: 16
                                font.bold: true
                            }

                            StageStep {
                                step: 1
                                title: "Normalize"
                                detail: "gray conversion, denoise, background estimate"
                                accent: theme.cyan
                                ink: theme.ink
                                muted: theme.muted
                            }

                            StageStep {
                                step: 2
                                title: "Segment"
                                detail: "contrast mask, edge fusion, morphology cleanup"
                                accent: theme.blue
                                ink: theme.ink
                                muted: theme.muted
                            }

                            StageStep {
                                step: 3
                                title: "Explain"
                                detail: "shape features, scoring, CSV/JSON reports"
                                accent: theme.green
                                ink: theme.ink
                                muted: theme.muted
                            }
                        }
                    }

                    MetricTile {
                        title: "DEFECT COUNT"
                        value: inspectionController.defectCount.toString()
                        detail: inspectionController.defectSummary()
                        accent: inspectionController.defectCount > 0 ? theme.red : theme.green
                        ink: theme.ink
                        muted: theme.muted
                    }

                    MetricTile {
                        title: "PROCESS THROUGHPUT"
                        value: inspectionController.throughput.toFixed(2)
                        detail: "images per second"
                        accent: theme.green
                        ink: theme.ink
                        muted: theme.muted
                    }

                    AppPanel {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        panelColor: theme.panel
                        borderColor: theme.line

                        ColumnLayout {
                            anchors.fill: parent
                            anchors.margins: 16
                            spacing: 10

                            Label {
                                text: "Defect Details"
                                color: theme.ink
                                font.pixelSize: 16
                                font.bold: true
                            }

                            ScrollView {
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                clip: true

                                ListView {
                                    model: inspectionController.defectRows
                                    spacing: 8
                                    delegate: DefectCard {
                                        rowText: modelData
                                        ink: theme.ink
                                        amber: theme.amber
                                        red: theme.red
                                        cyan: theme.cyan
                                        blue: theme.blue
                                    }
                                }
                            }

                            Label {
                                text: inspectionController.status
                                color: inspectionController.busy ? theme.blue : theme.muted
                                wrapMode: Text.WordWrap
                                Layout.fillWidth: true
                            }
                        }
                    }
                }

                AppPanel {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    panelColor: theme.panel
                    borderColor: theme.line

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 16
                        spacing: 12

                        RowLayout {
                            Layout.fillWidth: true
                            Label {
                                text: "Annotated Result"
                                color: theme.ink
                                font.pixelSize: 16
                                font.bold: true
                                Layout.fillWidth: true
                            }
                            Label {
                                text: inspectionController.outputPath.length > 0 ? "output_qml" : "waiting"
                                color: theme.muted
                                font.pixelSize: 12
                            }
                        }

                        Rectangle {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            radius: 8
                            color: "#0f172a"
                            border.color: "#1f2937"

                            Rectangle {
                                anchors.left: parent.left
                                anchors.right: parent.right
                                anchors.top: parent.top
                                height: 42
                                color: "#111c31"
                                border.color: "#24324a"

                                RowLayout {
                                    anchors.fill: parent
                                    anchors.leftMargin: 14
                                    anchors.rightMargin: 14
                                    spacing: 10

                                    Label {
                                        text: inspectionController.outputPath.length > 0 ? "annotated overlay loaded" : "preview standby"
                                        color: "#dbeafe"
                                        font.pixelSize: 12
                                        font.bold: true
                                        Layout.fillWidth: true
                                    }

                                    StatusPill {
                                        label: "DEFECTS"
                                        value: inspectionController.defectCount.toString()
                                        accent: inspectionController.defectCount > 0 ? theme.red : theme.green
                                        ink: theme.ink
                                    }
                                }
                            }

                            Image {
                                anchors.fill: parent
                                anchors.leftMargin: 16
                                anchors.rightMargin: 16
                                anchors.topMargin: 58
                                anchors.bottomMargin: 16
                                source: inspectionController.outputPath
                                fillMode: Image.PreserveAspectFit
                                cache: false
                                asynchronous: true
                                visible: inspectionController.outputPath.length > 0
                            }

                            Column {
                                anchors.centerIn: parent
                                spacing: 8
                                visible: inspectionController.outputPath.length === 0
                                Label {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: "Inspection preview"
                                    color: "#e5e7eb"
                                    font.pixelSize: 22
                                    font.bold: true
                                }
                                Label {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: "Select an image to generate annotated results"
                                    color: "#9ca3af"
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
