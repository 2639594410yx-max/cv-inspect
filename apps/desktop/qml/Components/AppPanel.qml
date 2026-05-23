import QtQuick

Item {
    id: root

    property color panelColor: "#ffffff"
    property color borderColor: "#d6dce8"
    property color topLineColor: Qt.rgba(borderColor.r, borderColor.g, borderColor.b, 0.45)
    property color shadowColor: "#b8c4d6"
    default property alias content: contentLayer.data

    clip: false

    Rectangle {
        x: 0
        y: 5
        width: root.width
        height: root.height
        radius: 8
        color: root.shadowColor
        opacity: 0.18
    }

    Rectangle {
        id: surface
        anchors.fill: parent
        color: root.panelColor
        radius: 8
        border.color: root.borderColor

        Rectangle {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 1
            height: 1
            color: root.topLineColor
            opacity: 0.9
        }
    }

    Item {
        id: contentLayer
        anchors.fill: surface
    }
}
