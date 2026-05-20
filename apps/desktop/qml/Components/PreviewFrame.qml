import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root

    property string headerText: ""
    property string statusLabel: ""
    property string statusValue: ""
    property color frameColor: "#0f172a"
    property color headerColor: "#111c31"
    property color borderColor: "#24324a"
    property color headerTextColor: "#dbeafe"
    property color ink: "#172033"
    property color statusAccent: "#15803d"
    default property alias content: contentLayer.data

    radius: 8
    color: root.frameColor
    border.color: root.borderColor
    clip: true

    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        height: 46
        color: root.headerColor
        border.color: root.borderColor

        Rectangle {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            height: 1
            color: "#ffffff"
            opacity: 0.08
        }

        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 14
            anchors.rightMargin: 14
            spacing: 10

            Label {
                Layout.fillWidth: true
                text: root.headerText
                color: root.headerTextColor
                font.pixelSize: 12
                font.bold: true
                elide: Text.ElideRight
            }

            StatusPill {
                label: root.statusLabel
                value: root.statusValue
                accent: root.statusAccent
                ink: root.ink
            }
        }
    }

    Item {
        id: contentLayer
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        anchors.leftMargin: 14
        anchors.rightMargin: 14
        anchors.topMargin: 62
        anchors.bottomMargin: 14
        clip: true
    }
}
