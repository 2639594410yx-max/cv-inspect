import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root

    property string heading
    property string subheading
    property color panelColor: "#ffffff"
    property color borderColor: "#d6dce8"
    property color ink: "#172033"
    property color muted: "#687386"
    property color accent: "#2563eb"
    default property alias actions: actionRow.data

    color: root.panelColor
    border.color: root.borderColor
    clip: true

    gradient: Gradient {
        GradientStop { position: 0.0; color: "#ffffff" }
        GradientStop { position: 1.0; color: Qt.rgba(root.accent.r, root.accent.g, root.accent.b, 0.06) }
    }

    Rectangle {
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        width: 5
        color: root.accent
    }

    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        height: 1
        color: "#ffffff"
        opacity: 0.82
    }

    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: 1
        color: root.borderColor
    }

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 24
        anchors.rightMargin: 24
        spacing: 14

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 2

            Label {
                text: heading
                color: ink
                font.pixelSize: 22
                font.bold: true
                Layout.fillWidth: true
                elide: Text.ElideRight
            }

            Label {
                text: subheading
                color: muted
                font.pixelSize: 12
                Layout.fillWidth: true
                elide: Text.ElideRight
            }
        }

        RowLayout {
            id: actionRow
            spacing: 10
        }
    }
}
