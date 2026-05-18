import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    property string title: ""
    property string value: ""
    property string detail: ""
    property color accent: "#2563eb"
    property color ink: "#172033"
    property color muted: "#687386"

    Layout.fillWidth: true
    implicitHeight: 104
    color: "#f9fbff"
    radius: 8
    border.color: "#dfe5ef"

    Rectangle {
        width: 4
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        radius: 2
        color: accent
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.leftMargin: 16
        anchors.rightMargin: 14
        anchors.topMargin: 12
        anchors.bottomMargin: 12
        spacing: 4

        Label {
            text: title
            color: muted
            font.pixelSize: 12
            font.bold: true
        }

        Label {
            text: value
            color: ink
            font.pixelSize: 30
            font.bold: true
            Layout.fillWidth: true
            elide: Text.ElideRight
        }

        Label {
            text: detail
            color: muted
            font.pixelSize: 12
            Layout.fillWidth: true
            elide: Text.ElideRight
        }
    }
}
