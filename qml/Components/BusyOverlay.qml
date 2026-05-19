import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root

    property string title: "Working"
    property string detail: ""
    property color panelColor: "#0f172a"
    property color borderColor: "#273449"
    property color ink: "#f8fafc"
    property color muted: "#94a3b8"
    property color accent: "#22d3ee"

    color: "#80020a16"
    radius: 8

    Rectangle {
        anchors.centerIn: parent
        width: Math.min(parent.width - 48, 360)
        height: 132
        radius: 8
        color: root.panelColor
        border.color: root.borderColor

        RowLayout {
            anchors.fill: parent
            anchors.margins: 22
            spacing: 16

            BusyIndicator {
                id: spinner
                running: root.visible
                Layout.preferredWidth: 44
                Layout.preferredHeight: 44
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 6

                Label {
                    text: root.title
                    color: root.ink
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }

                Label {
                    text: root.detail
                    color: root.muted
                    font.pixelSize: 12
                    wrapMode: Text.WordWrap
                    lineHeight: 1.15
                    Layout.fillWidth: true
                    Layout.maximumHeight: 48
                }

                Rectangle {
                    id: progressTrack

                    Layout.fillWidth: true
                    Layout.preferredHeight: 3
                    radius: 2
                    color: root.borderColor
                    clip: true

                    Rectangle {
                        width: progressTrack.width * 0.48
                        height: progressTrack.height
                        radius: progressTrack.radius
                        color: root.accent

                        SequentialAnimation on x {
                            running: root.visible
                            loops: Animation.Infinite
                            NumberAnimation {
                                from: -progressTrack.width * 0.48
                                to: progressTrack.width
                                duration: 1050
                                easing.type: Easing.InOutCubic
                            }
                        }
                    }
                }
            }
        }
    }
}
