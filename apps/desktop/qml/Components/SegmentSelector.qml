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

    Rectangle {
        anchors.fill: parent
        radius: 8
        color: "#eef3f9"
        border.color: "#d7e1ee"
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
                color: active ? root.accent : mouseArea.containsMouse ? "#f8fbff" : "transparent"
                border.color: active ? Qt.lighter(root.accent, 1.20) : "transparent"

                Label {
                    anchors.centerIn: parent
                    text: modelData
                    color: segment.active ? "white" : root.ink
                    font.pixelSize: 12
                    font.bold: segment.active
                }

                MouseArea {
                    id: mouseArea
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.selected(String(modelData))
                }
            }
        }
    }
}
