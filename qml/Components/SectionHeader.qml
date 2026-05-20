import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

RowLayout {
    id: root

    property string title: ""
    property string detail: ""
    property color ink: "#172033"
    property color muted: "#687386"

    Layout.fillWidth: true
    spacing: 10

    Label {
        Layout.fillWidth: true
        text: root.title
        color: root.ink
        font.pixelSize: 16
        font.bold: true
        elide: Text.ElideRight
    }

    Label {
        visible: root.detail.length > 0
        text: root.detail
        color: root.muted
        font.pixelSize: 12
        elide: Text.ElideRight
    }
}
