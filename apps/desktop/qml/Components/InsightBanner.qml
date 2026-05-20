import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root

    property string label: ""
    property string detail: ""
    property string mark: "i"
    property color accent: "#2563eb"
    property color ink: "#172033"
    property color muted: "#647187"

    Layout.fillWidth: true
    implicitHeight: Math.max(66, content.implicitHeight + 22)
    radius: 8
    color: Qt.rgba(accent.r, accent.g, accent.b, 0.07)
    border.color: Qt.rgba(accent.r, accent.g, accent.b, 0.20)
    clip: true

    Rectangle {
        width: 3
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        color: root.accent
    }

    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        height: 1
        color: Qt.rgba(255, 255, 255, 0.72)
    }

    RowLayout {
        id: content
        anchors.fill: parent
        anchors.leftMargin: 14
        anchors.rightMargin: 12
        anchors.topMargin: 12
        anchors.bottomMargin: 12
        spacing: 12

        Rectangle {
            Layout.preferredWidth: 32
            Layout.preferredHeight: 32
            radius: 8
            color: Qt.rgba(root.accent.r, root.accent.g, root.accent.b, 0.16)
            border.color: Qt.rgba(root.accent.r, root.accent.g, root.accent.b, 0.35)
            Layout.alignment: Qt.AlignTop

            Label {
                anchors.centerIn: parent
                text: root.mark
                color: root.accent
                font.pixelSize: 13
                font.bold: true
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 3

            Label {
                text: root.label
                color: root.ink
                font.pixelSize: 13
                font.bold: true
                elide: Text.ElideRight
                Layout.fillWidth: true
            }

            Label {
                text: root.detail
                color: root.muted
                font.pixelSize: 12
                wrapMode: Text.WordWrap
                lineHeight: 1.12
                Layout.fillWidth: true
            }
        }
    }
}
