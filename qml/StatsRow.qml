import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic

// Raden med Forrige, «X treff · side Y av Z» og Neste.
// Den vet ingenting om JokeController: tallene får den inn som properties,
// og knappetrykk sendes ut som signaler som Main.qml kobler til kontrolleren.
RowLayout {
    id: root

    // --- Inn: det raden skal vise ---
    property int currentPage
    property int totalPages
    property int totalJokes
    property string searchTerm
    property bool isEmpty
    property bool busy          // sann mens en forespørsel pågår
    property color textColor: "black"

    // --- Ut: det som skjer når brukeren trykker ---
    signal previousClicked()
    signal nextClicked()

    AppButton {
        text: qsTr("Forrige")
        enabled: !root.busy && root.currentPage > 1
        onClicked: root.previousClicked()
    }
    Label {
        Layout.fillWidth: true
        horizontalAlignment: Text.AlignHCenter
        color: root.textColor
        wrapMode: Text.WordWrap
        text: root.isEmpty
              ? qsTr("Ingen vitser funnet for «%1»").arg(root.searchTerm)
              : qsTr("%1 treff · side %2 av %3")
                    .arg(root.totalJokes)
                    .arg(root.currentPage)
                    .arg(root.totalPages)
    }
    AppButton {
        text: qsTr("Neste")
        enabled: !root.busy && root.currentPage < root.totalPages
        onClicked: root.nextClicked()
    }
}
