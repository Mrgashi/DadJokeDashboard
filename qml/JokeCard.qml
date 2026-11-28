import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic

Rectangle {
    id: root

    property string setup
    property string punchline
    property bool punchlineVisible: true
    property string jokeId
    property color textColor: "black"

    implicitHeight: card.implicitHeight + 32
    radius: 8
    color: "transparent"
    border.color: root.textColor

    ColumnLayout {
        id: card
        anchors.fill: parent
        anchors.margins: 16
        spacing: 8

        Label {
            Layout.fillWidth: true
            text: root.setup
            color: root.textColor
            font.pixelSize: 16
            wrapMode: Text.WordWrap
        }
        Label {
            Layout.fillWidth: true
            text: root.punchline
            visible: root.punchlineVisible
            color: root.textColor
            font.pixelSize: 16
            font.italic: true
            wrapMode: Text.WordWrap
        }
        Label {
            text: qsTr("ID: %1").arg(root.jokeId)
            visible: root.jokeId !== ""
            color: root.textColor
            opacity: 0.6
            font.pixelSize: 11
        }
    }
}
