import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    property string rowText: ""
    property color ink: "#172033"
    property color amber: "#b45309"
    property color red: "#b91c1c"
    property color cyan: "#0891b2"
    property color blue: "#2563eb"

    width: ListView.view ? ListView.view.width : 320
    height: 58
    radius: 7
    color: "#f9fbff"
    border.color: "#dfe5ef"

    RowLayout {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 10

        Rectangle {
            Layout.preferredWidth: 8
            Layout.fillHeight: true
            radius: 4
            color: rowText.indexOf("scratch") >= 0 ? amber
                 : rowText.indexOf("spot") >= 0 ? red
                 : rowText.indexOf("edge_chip") >= 0 ? cyan
                 : blue
        }

        Label {
            text: rowText
            color: ink
            font.family: "Consolas"
            font.pixelSize: 12
            wrapMode: Text.WrapAnywhere
            Layout.fillWidth: true
        }
    }
}
