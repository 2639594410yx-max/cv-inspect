import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    property string label: ""
    property color fill: "#263244"
    property color textColor: "#dbeafe"

    Layout.alignment: Qt.AlignHCenter
    width: 44
    height: 44
    radius: 8
    color: fill
    border.color: fill === "#263244" ? "#3a4658" : fill

    Text {
        anchors.centerIn: parent
        text: label
        color: textColor
        font.pixelSize: label.length > 3 ? 10 : 12
        font.bold: true
    }
}
