import QtQuick
import QtQuick.Controls

Button {
    id: control
    property color accent: "#2563eb"

    implicitHeight: 38
    padding: 12
    font.pixelSize: 13
    font.bold: true

    background: Rectangle {
        radius: 6
        color: control.enabled ? control.accent : "#aeb7c6"
    }

    contentItem: Text {
        text: control.text
        color: "white"
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        font: control.font
    }
}
