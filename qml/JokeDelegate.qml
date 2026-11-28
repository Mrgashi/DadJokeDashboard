import QtQuick
import QtQuick.Controls.Basic

// Én rad i resultatlisten. ListView lager én slik per vits i modellen.
// required property: verdiene fylles inn automatisk fra modellens roller
// (roleNames i JokeModel), pluss index som ListView alltid gir.
Rectangle {
    id: root

    // --- Inn fra modellen (via ListView) ---
    required property int index
    required property string jokeId
    required property string setup
    required property string punchline
    required property int wordCount

    // --- Inn fra Main.qml ---
    property bool selected: false
    property color textColor: "black"
    property color accentColor: "#3d7bd9"

    // --- Ut: brukeren klikket på denne raden ---
    signal clicked(int row)

    implicitHeight: rowContent.implicitHeight + 16
    radius: 8
    color: root.selected ? Qt.rgba(0.24, 0.48, 0.85, 0.15) : "transparent"
    border.color: root.selected ? root.accentColor : "transparent"

    Column {
        id: rowContent
        x: 8
        y: 8
        width: parent.width - 16
        spacing: 2

        Label {
            width: parent.width
            text: root.setup
            color: root.textColor
            font.bold: true
            wrapMode: Text.WordWrap
        }
        Label {
            width: parent.width
            text: root.punchline
            visible: root.punchline !== ""
            color: root.textColor
            wrapMode: Text.WordWrap
        }
        Label {
            text: qsTr("%n ord", "", root.wordCount)
            color: root.textColor
            opacity: 0.6
            font.pixelSize: 11
        }
    }

    TapHandler {
        onTapped: root.clicked(root.index)
    }
    HoverHandler {
        cursorShape: Qt.PointingHandCursor
    }
}
