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

        WorkspaceRail {
            primaryLabel: "CV"
            secondaryLabel: "ALG"
            tertiaryLabel: "RPT"
            buildInfo: inspectionController.buildInfo
            railColor: theme.rail
            accent: theme.blue
            secondaryText: theme.paleBlue
            tertiaryText: theme.paleGreen
            ghost: theme.ghost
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
                accent: theme.cyan

                StatusPill {
                    label: "PROFILE"
                    value: inspectionController.profile
                    accent: theme.cyan
                    ink: theme.ink
                }

                StatusPill {
                    label: "BACKEND"
                    value: inspectionController.backend
                    accent: inspectionController.backend === "halcon" ? theme.amber : theme.blue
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
                            Layout.preferredHeight: 286
                            panelColor: theme.panel
                            borderColor: theme.line

                            ColumnLayout {
                                anchors.fill: parent
                                anchors.margins: 16
                                spacing: 10

                                SectionHeader {
                                    title: "Input"
                                    ink: theme.ink
                                    muted: theme.muted
                                }

                                Label { text: "Profile"; color: theme.muted; font.pixelSize: 12 }
                                SegmentSelector {
                                    options: ["sensitive", "balanced", "strict"]
                                    currentValue: inspectionController.profile
                                    accent: theme.cyan
                                    ink: theme.ink
                                    muted: theme.muted
                                    Layout.fillWidth: true
                                    onSelected: function(value) { inspectionController.profile = value }
                                }

                                Label { text: "Vision backend"; color: theme.muted; font.pixelSize: 12 }
                                SegmentSelector {
                                    options: ["opencv", "halcon"]
                                    currentValue: inspectionController.backend
                                    accent: inspectionController.backend === "halcon" ? theme.amber : theme.blue
                                    ink: theme.ink
                                    muted: theme.muted
                                    Layout.fillWidth: true
                                    onSelected: function(value) { inspectionController.backend = value }
                                }

                                InsightBanner {
                                    label: inspectionController.inputPath.length > 0 ? "Image ready" : "Waiting for image"
                                    detail: inspectionController.inputPath.length > 0
                                            ? inspectionController.inputPath
                                            : "Open an inspection image to enable the run pipeline."
                                    mark: "IN"
                                    accent: inspectionController.inputPath.length > 0 ? theme.green : theme.cyan
                                    ink: theme.ink
                                    muted: theme.muted
                                    Layout.fillWidth: true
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

                                SectionHeader {
                                    title: "Inspection Pipeline"
                                    ink: theme.ink
                                    muted: theme.muted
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
                            Layout.preferredHeight: 200
                            panelColor: theme.panel
                            borderColor: theme.line

                            ColumnLayout {
                                anchors.fill: parent
                                anchors.margins: 16
                                spacing: 10

                                RowLayout {
                                    Layout.fillWidth: true
                                    spacing: 10

                                    Label {
                                        Layout.fillWidth: true
                                        text: "Run History"
                                        color: theme.ink
                                        font.pixelSize: 16
                                        font.bold: true
                                    }

                                    StatusPill {
                                        label: "RECENT"
                                        value: inspectionController.historyRows.length
                                        accent: theme.cyan
                                    }
                                }

                                HistoryList {
                                    Layout.fillWidth: true
                                    Layout.fillHeight: true
                                    rows: inspectionController.historyRows
                                    emptyText: "No completed runs yet."
                                    surface: "#f8fafc"
                                    borderColor: theme.line
                                    ink: theme.ink
                                    muted: theme.muted
                                    accent: theme.cyan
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

                                SectionHeader {
                                    title: "Defect Details"
                                    ink: theme.ink
                                    muted: theme.muted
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

                                InsightBanner {
                                    label: inspectionController.busy ? "Inspection in progress" : "Inspection status"
                                    detail: inspectionController.status
                                    mark: inspectionController.busy ? "RUN" : "OK"
                                    accent: inspectionController.busy ? theme.amber : theme.cyan
                                    ink: theme.ink
                                    muted: theme.muted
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

                        SectionHeader {
                            title: "Annotated Result"
                            detail: inspectionController.outputPath.length > 0 ? "output_qml" : "waiting"
                            ink: theme.ink
                            muted: theme.muted
                        }

                        PreviewFrame {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            frameColor: theme.preview
                            headerColor: theme.previewTop
                            borderColor: theme.previewLine
                            headerTextColor: theme.paleBlue
                            ink: theme.ink
                            headerText: inspectionController.outputPath.length > 0 ? "annotated overlay loaded" : "preview standby"
                            statusLabel: "DEFECTS"
                            statusValue: inspectionController.defectCount.toString()
                            statusAccent: inspectionController.defectCount > 0 ? theme.red : theme.green

                            Image {
                                anchors.fill: parent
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

                            InspectionLens {
                                anchors.left: parent.left
                                anchors.right: parent.right
                                anchors.bottom: parent.bottom
                                visible: inspectionController.outputPath.length > 0 && !inspectionController.busy
                                defectCount: inspectionController.defectCount
                                throughput: inspectionController.throughput
                                rows: inspectionController.defectRows
                                accent: inspectionController.defectCount > 0 ? theme.red : theme.green
                                ink: theme.ink
                                muted: theme.muted
                                line: theme.previewLine
                            }
                        }
                    }
                }
            }
        }
    }
}
