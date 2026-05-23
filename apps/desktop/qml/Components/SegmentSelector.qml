import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root

    property var options: []
    property string currentValue: ""
    property color accent: "#2563eb"
    property color ink: "#172033"
    property color muted: "#647187"

    signal selected(string value)

    implicitHeight: 42
    opacity: enabled ? 1.0 : 0.62

    Rectangle {
        anchors.fill: parent
        radius: 8
        color: "#eef3f8"
        border.color: "#d4deeb"

        Rectangle {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 1
            height: 1
            color: "#ffffff"
            opacity: 0.82
        }
    }

    RowLayout {
        anchors.fill: parent
        anchors.margins: 4
        spacing: 4

        Repeater {
            model: root.options

            delegate: Rectangle {
                id: segment
                property bool active: String(modelData) === root.currentValue

                Layout.fillWidth: true
                Layout.fillHeight: true
                radius: 6
                color: active ? root.accent : mouseArea.containsMouse ? "#ffffff" : "transparent"
                border.color: active ? Qt.lighter(root.accent, 1.20) : "transparent"

                Label {
                    anchors.centerIn: parent
                    text: modelData
                    color: segment.active ? "white" : root.ink
                    font.pixelSize: 12
                    font.bold: segment.active
                    elide: Text.ElideRight
                    width: parent.width - 8
                    horizontalAlignment: Text.AlignHCenter
                }

                MouseArea {
                    id: mouseArea
                    anchors.fill: parent
                    enabled: root.enabled
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.selected(String(modelData))
                }
            }
        }
    }
}
