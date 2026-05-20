import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root

    property string primaryLabel: ""
    property string secondaryLabel: ""
    property string tertiaryLabel: ""
    property string buildInfo: ""
    property color railColor: "#111827"
    property color accent: "#2563eb"
    property color secondaryText: "#dbeafe"
    property color tertiaryText: "#d1fae5"
    property color ghost: "#94a3b8"

    Layout.preferredWidth: 78
    Layout.fillHeight: true
    color: root.railColor

    Rectangle {
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        width: 1
        color: "#243047"
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 12

        Rectangle {
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredWidth: 48
            Layout.preferredHeight: 48
            radius: 8
            color: root.accent
            border.color: Qt.rgba(1, 1, 1, 0.18)

            Rectangle {
                anchors.fill: parent
                anchors.margins: 5
                radius: 7
                color: "transparent"
                border.color: "#ffffff"
                opacity: 0.22
            }

            Text {
                anchors.centerIn: parent
                text: root.primaryLabel
                color: "white"
                font.pixelSize: root.primaryLabel.length > 3 ? 10 : 12
                font.bold: true
            }
        }

        Rectangle {
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredWidth: 28
            Layout.preferredHeight: 1
            color: "#2f3b52"
        }

        RailItem {
            label: root.secondaryLabel
            textColor: root.secondaryText
        }

        RailItem {
            label: root.tertiaryLabel
            textColor: root.tertiaryText
        }

        Item { Layout.fillHeight: true }

        Rectangle {
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredWidth: 36
            Layout.preferredHeight: 36
            radius: 8
            color: "#1f2937"
            border.color: "#334155"

            Text {
                anchors.centerIn: parent
                text: "v"
                color: root.ghost
                font.pixelSize: 13
                font.bold: true
            }
        }

        Label {
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredWidth: 58
            text: root.buildInfo
            color: root.ghost
            horizontalAlignment: Text.AlignHCenter
            font.pixelSize: 10
            elide: Text.ElideRight
        }
    }
}
