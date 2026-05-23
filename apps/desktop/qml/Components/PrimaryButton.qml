import QtQuick
import QtQuick.Controls

Button {
    id: control
    property color accent: "#2563eb"

    implicitWidth: Math.max(112, contentItem.implicitWidth + leftPadding + rightPadding)
    implicitHeight: 42
    leftPadding: 18
    rightPadding: 18
    font.pixelSize: 13
    font.bold: true
    hoverEnabled: true

    background: Rectangle {
        radius: 8
        color: !control.enabled ? "#b7c1d0"
             : control.down ? Qt.darker(control.accent, 1.18)
             : control.accent
        border.color: control.enabled ? Qt.lighter(control.accent, 1.22) : "#aeb7c6"
        opacity: control.enabled ? 1.0 : 0.72

        gradient: Gradient {
            GradientStop {
                position: 0.0
                color: !control.enabled ? "#c7d0dc"
                     : control.hovered ? Qt.lighter(control.accent, 1.16)
                     : Qt.lighter(control.accent, 1.08)
            }
            GradientStop {
                position: 1.0
                color: !control.enabled ? "#aeb8c6"
                     : control.down ? Qt.darker(control.accent, 1.18)
                     : control.accent
            }
        }

        Rectangle {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 1
            height: 1
            color: "white"
            opacity: control.enabled ? 0.28 : 0.12
        }
    }

    contentItem: Text {
        text: control.text
        color: "white"
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        font: control.font
    }
}
