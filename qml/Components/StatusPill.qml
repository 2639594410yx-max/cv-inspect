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
    radius: 6
    color: "#f8fafc"
    border.color: "#d8e0ec"

    RowLayout {
        id: pillRow
        anchors.centerIn: parent
        spacing: 8

        Rectangle {
            Layout.preferredWidth: 8
            Layout.preferredHeight: 8
            radius: 4
            color: accent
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
