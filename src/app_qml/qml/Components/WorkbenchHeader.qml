import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    property string heading
    property string subheading
    property color panelColor: "#ffffff"
    property color borderColor: "#d6dce8"
    property color ink: "#172033"
    property color muted: "#687386"
    default property alias actions: actionRow.data

    color: panelColor
    border.color: borderColor

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 22
        anchors.rightMargin: 22
        spacing: 14

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 2

            Label {
                text: heading
                color: ink
                font.pixelSize: 20
                font.bold: true
            }

            Label {
                text: subheading
                color: muted
                font.pixelSize: 12
            }
        }

        RowLayout {
            id: actionRow
            spacing: 14
        }
    }
}
