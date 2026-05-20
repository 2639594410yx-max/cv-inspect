import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    property int step: 1
    property string title: ""
    property string detail: ""
    property color accent: "#2563eb"
    property color ink: "#172033"
    property color muted: "#687386"

    Layout.fillWidth: true
    implicitHeight: 68
    radius: 8
    color: "#f6f9fd"
    border.color: "#d9e2ef"

    Rectangle {
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        width: 3
        radius: 2
        color: accent
        opacity: 0.78
    }

    RowLayout {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 10

        Rectangle {
            Layout.preferredWidth: 28
            Layout.preferredHeight: 28
            radius: 14
            color: Qt.rgba(accent.r, accent.g, accent.b, 0.12)
            border.color: Qt.rgba(accent.r, accent.g, accent.b, 0.42)

            Label {
                anchors.centerIn: parent
                text: step
                color: accent
                font.bold: true
                font.pixelSize: 12
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 2

            Label {
                text: title
                color: ink
                font.pixelSize: 13
                font.bold: true
                Layout.fillWidth: true
                elide: Text.ElideRight
            }

            Label {
                text: detail
                color: muted
                font.pixelSize: 11
                Layout.fillWidth: true
                elide: Text.ElideRight
            }
        }
    }
}
