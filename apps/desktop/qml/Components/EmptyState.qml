import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ColumnLayout {
    property string mark: "--"
    property string title
    property string detail
    property color accent: "#2563eb"
    property color ink: "#e5e7eb"
    property color muted: "#9ca3af"

    spacing: 10

    Rectangle {
        Layout.alignment: Qt.AlignHCenter
        width: 54
        height: 54
        radius: 27
        color: Qt.rgba(accent.r, accent.g, accent.b, 0.16)
        border.color: Qt.rgba(accent.r, accent.g, accent.b, 0.42)

        Label {
            anchors.centerIn: parent
            text: mark
            color: ink
            font.pixelSize: 17
            font.bold: true
        }
    }

    Label {
        Layout.alignment: Qt.AlignHCenter
        text: title
        color: ink
        font.pixelSize: 22
        font.bold: true
    }

    Label {
        Layout.alignment: Qt.AlignHCenter
        Layout.maximumWidth: 360
        horizontalAlignment: Text.AlignHCenter
        text: detail
        color: muted
        wrapMode: Text.WordWrap
    }
}
