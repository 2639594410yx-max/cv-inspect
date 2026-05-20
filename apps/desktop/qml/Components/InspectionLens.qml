import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root

    property int defectCount: 0
    property double throughput: 0
    property var rows: []
    property color accent: "#0f8aa6"
    property color ink: "#172033"
    property color muted: "#647187"
    property color line: "#cbd6e6"

    implicitHeight: 138
    height: implicitHeight
    radius: 8
    color: "#eef5fb"
    border.color: root.line
    opacity: 0.96

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 9

        RowLayout {
            Layout.fillWidth: true
            spacing: 10

            Label {
                Layout.fillWidth: true
                text: "Inspection Lens"
                color: root.ink
                font.pixelSize: 13
                font.bold: true
                elide: Text.ElideRight
            }

            Rectangle {
                Layout.preferredWidth: 86
                Layout.preferredHeight: 24
                radius: 6
                color: Qt.rgba(root.accent.r, root.accent.g, root.accent.b, 0.13)
                border.color: Qt.rgba(root.accent.r, root.accent.g, root.accent.b, 0.34)

                Label {
                    anchors.centerIn: parent
                    text: root.defectCount + " ROI"
                    color: root.accent
                    font.pixelSize: 11
                    font.bold: true
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Repeater {
                model: [
                    { label: "defects", value: root.defectCount.toString() },
                    { label: "throughput", value: root.throughput.toFixed(2) + " fps" },
                    { label: "review", value: root.defectCount > 0 ? "needs triage" : "pass" }
                ]

                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 42
                    radius: 7
                    color: "#f8fbff"
                    border.color: root.line

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 7
                        spacing: 1

                        Label {
                            text: modelData.value
                            color: root.ink
                            font.pixelSize: 13
                            font.bold: true
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }

                        Label {
                            text: modelData.label
                            color: root.muted
                            font.pixelSize: 10
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                    }
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Rectangle {
                Layout.preferredWidth: 8
                Layout.preferredHeight: 8
                radius: 4
                color: root.defectCount > 0 ? "#be3144" : "#17835a"
            }

            Label {
                Layout.fillWidth: true
                text: root.defectCount > 0 && root.rows.length > 0 ? root.rows[0] : "No active defect region selected."
                color: root.muted
                font.family: "Consolas"
                font.pixelSize: 11
                elide: Text.ElideRight
            }
        }
    }
}
