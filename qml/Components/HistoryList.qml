import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root

    property var rows: []
    property string emptyText: "No completed runs yet."
    property color surface: "#f8fafc"
    property color borderColor: "#dfe5ef"
    property color ink: "#172033"
    property color muted: "#687386"
    property color accent: "#1d9bf0"

    implicitHeight: 120

    Rectangle {
        anchors.fill: parent
        visible: root.rows.length === 0
        radius: 8
        color: root.surface
        border.color: root.borderColor

        ColumnLayout {
            anchors.centerIn: parent
            width: parent.width - 32
            spacing: 6

            Rectangle {
                Layout.alignment: Qt.AlignHCenter
                width: 28
                height: 28
                radius: 14
                color: Qt.rgba(root.accent.r, root.accent.g, root.accent.b, 0.10)

                Rectangle {
                    anchors.centerIn: parent
                    width: 8
                    height: 8
                    radius: 4
                    color: root.accent
                }
            }

            Label {
                Layout.fillWidth: true
                horizontalAlignment: Text.AlignHCenter
                text: root.emptyText
                color: root.muted
                font.pixelSize: 12
                elide: Text.ElideRight
            }
        }
    }

    ScrollView {
        anchors.fill: parent
        visible: root.rows.length > 0
        clip: true

        ListView {
            id: list
            model: root.rows
            spacing: 8
            boundsBehavior: Flickable.StopAtBounds

            delegate: Rectangle {
                width: list.width
                height: 42
                radius: 8
                color: root.surface
                border.color: root.borderColor

                Rectangle {
                    width: 3
                    radius: 2
                    color: root.accent
                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.bottom: parent.bottom
                }

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 12
                    anchors.rightMargin: 10
                    spacing: 10

                    Rectangle {
                        Layout.preferredWidth: 22
                        Layout.preferredHeight: 22
                        radius: 6
                        color: Qt.rgba(root.accent.r, root.accent.g, root.accent.b, 0.12)

                        Label {
                            anchors.centerIn: parent
                            text: index + 1
                            color: root.accent
                            font.pixelSize: 11
                            font.bold: true
                        }
                    }

                    Label {
                        Layout.fillWidth: true
                        text: modelData
                        color: root.ink
                        font.pixelSize: 11
                        elide: Text.ElideRight
                    }
                }
            }
        }
    }
}
