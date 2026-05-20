import QtQuick

Rectangle {
    property color panelColor: "#ffffff"
    property color borderColor: "#d6dce8"
    property color topLineColor: Qt.rgba(borderColor.r, borderColor.g, borderColor.b, 0.45)

    color: panelColor
    radius: 8
    border.color: borderColor

    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.margins: 1
        height: 1
        color: topLineColor
        opacity: 0.8
    }
}
