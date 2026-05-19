import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import "Components"

ApplicationWindow {
    id: window
    width: 1440
    height: 900
    minimumWidth: 1180
    minimumHeight: 760
    visible: true
    title: "CV Inspect"
    color: AppTheme.background
    readonly property QtObject theme: AppTheme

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
                RailItem { label: "ALG"; textColor: theme.paleBlue }
                RailItem { label: "RPT"; textColor: theme.paleGreen }

                Item { Layout.fillHeight: true }

                Label {
                    Layout.alignment: Qt.AlignHCenter
                    text: inspectionController.buildInfo
                    color: theme.ghost
                    font.pixelSize: 11
                }
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            WorkbenchHeader {
                Layout.fillWidth: true
                Layout.preferredHeight: 84
                heading: "Industrial Defect Inspection Workbench"
                subheading: "OpenCV morphology + contour features + explainable scoring"
                panelColor: theme.panel
                borderColor: theme.line
                ink: theme.ink
                muted: theme.muted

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

            RowLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.margins: 18
                spacing: 18
                clip: true

                ScrollView {
                    Layout.minimumWidth: 392
                    Layout.preferredWidth: 392
                    Layout.maximumWidth: 392
                    Layout.fillHeight: true
                    clip: true
                    ScrollBar.horizontal.policy: ScrollBar.AlwaysOff

                    ColumnLayout {
                        width: parent.width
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
                            Layout.preferredHeight: 190
                            panelColor: theme.panel
                            borderColor: theme.line

                            ColumnLayout {
                                anchors.fill: parent
                                anchors.margins: 16
                                spacing: 10

                                Label {
                                    text: "Run History"
                                    color: theme.ink
                                    font.pixelSize: 16
                                    font.bold: true
                                }

                                ScrollView {
                                    Layout.fillWidth: true
                                    Layout.fillHeight: true
                                    clip: true

                                    ListView {
                                        model: inspectionController.historyRows
                                        spacing: 8
                                        delegate: Rectangle {
                                            width: ListView.view.width
                                            height: 34
                                            radius: 6
                                            color: "#f8fafc"
                                            border.color: theme.line

                                            Label {
                                                anchors.fill: parent
                                                anchors.leftMargin: 10
                                                anchors.rightMargin: 10
                                                verticalAlignment: Text.AlignVCenter
                                                text: modelData
                                                color: theme.ink
                                                font.pixelSize: 11
                                                elide: Text.ElideRight
                                            }
                                        }
                                    }
                                }

                                Label {
                                    visible: inspectionController.historyRows.length === 0
                                    text: "No completed runs yet."
                                    color: theme.muted
                                    font.pixelSize: 12
                                }
                            }
                        }

                        AppPanel {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 260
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
                }

                AppPanel {
                    Layout.minimumWidth: 620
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
                            color: theme.preview
                            border.color: theme.previewLine

                            Rectangle {
                                anchors.left: parent.left
                                anchors.right: parent.right
                                anchors.top: parent.top
                                height: 42
                                color: theme.previewTop
                                border.color: theme.previewLine

                                RowLayout {
                                    anchors.fill: parent
                                    anchors.leftMargin: 14
                                    anchors.rightMargin: 14
                                    spacing: 10

                                    Label {
                                        text: inspectionController.outputPath.length > 0 ? "annotated overlay loaded" : "preview standby"
                                        color: theme.paleBlue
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

                            EmptyState {
                                anchors.centerIn: parent
                                visible: inspectionController.outputPath.length === 0 && !inspectionController.busy
                                mark: "CV"
                                title: "Inspection preview"
                                detail: "Select an image to generate annotated results."
                                accent: theme.cyan
                            }

                            BusyOverlay {
                                anchors.fill: parent
                                visible: inspectionController.busy
                                title: "Inspection running"
                                detail: "OpenCV segmentation and report generation are running in the background."
                                accent: theme.cyan
                            }
                        }
                    }
                }
            }
        }
    }
}
