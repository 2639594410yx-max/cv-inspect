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
    radius: 7
    color: "#f8fafc"
    border.color: "#dfe5ef"

    RowLayout {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 10

        Rectangle {
            Layout.preferredWidth: 28
            Layout.preferredHeight: 28
            radius: 14
            color: accent

            Label {
                anchors.centerIn: parent
                text: step
                color: "white"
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
