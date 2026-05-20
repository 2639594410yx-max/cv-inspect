import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    property string label: ""
    property string value: ""
    property color accent: "#2563eb"
    property color ink: "#172033"

    implicitHeight: 34
    implicitWidth: pillRow.implicitWidth + 24
    radius: 8
    color: Qt.rgba(accent.r, accent.g, accent.b, 0.08)
    border.color: Qt.rgba(accent.r, accent.g, accent.b, 0.24)

    RowLayout {
        id: pillRow
        anchors.centerIn: parent
        spacing: 8

        Rectangle {
            Layout.preferredWidth: 9
            Layout.preferredHeight: 9
            radius: 5
            color: accent
            border.color: Qt.rgba(1, 1, 1, 0.75)
        }

        Label {
            text: label
            color: "#687386"
            font.pixelSize: 11
            font.bold: true
        }

        Label {
            text: value
            color: ink
            font.pixelSize: 12
            font.bold: true
        }
    }
}
