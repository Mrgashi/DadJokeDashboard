import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic

// Panel med detaljer om én vits.
// joke er et kart (QVariantMap fra C++): {id, setup, punchline, wordCount, url}.
// Når ingenting er valgt, er kartet tomt og feltene er undefined, derfor ?? overalt.
Rectangle {
    id: root

    // --- Inn fra Main.qml ---
    property var joke: ({})
    property color textColor: "black"
    property color accentColor: "#3d7bd9"

    // --- Ut: brukeren trykket «Lukk» ---
    signal closeClicked()

    implicitHeight: details.implicitHeight + 24
    radius: 8
    color: "transparent"
    border.color: root.accentColor
    border.width: 2

    ColumnLayout {
        id: details
        anchors.fill: parent
        anchors.margins: 12
        spacing: 6

        RowLayout {
            Layout.fillWidth: true

            Label {
                Layout.fillWidth: true
                text: qsTr("Detaljer")
                color: root.textColor
                font.bold: true
            }
            AppButton {
                text: qsTr("Lukk")
                onClicked: root.closeClicked()
            }
        }
        Label {
            Layout.fillWidth: true
            text: root.joke.setup ?? ""
            color: root.textColor
            wrapMode: Text.WordWrap
        }
        Label {
            Layout.fillWidth: true
            text: root.joke.punchline ?? ""
            visible: text !== ""
            color: root.textColor
            font.italic: true
            wrapMode: Text.WordWrap
        }
        Label {
            text: qsTr("ID: %1 · %n ord", "", root.joke.wordCount ?? 0)
                      .arg(root.joke.id ?? "")
            color: root.textColor
            opacity: 0.6
        }
        Label {
            Layout.fillWidth: true
            text: "<a href=\"%1\">%1</a>".arg(root.joke.url ?? "")
            textFormat: Text.StyledText
            linkColor: root.accentColor
            elide: Text.ElideRight
            onLinkActivated: (link) => Qt.openUrlExternally(link)
        }
    }
}
