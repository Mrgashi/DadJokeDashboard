import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic
import DadJokeDashboard


ApplicationWindow {
    id: window
    width: 520
    height: 680
    minimumWidth: 380
    minimumHeight: 480
    visible: true
    title: qsTr("Dad Jokes")

    property bool lightMode: Application.styleHints.colorScheme === Qt.Light
    property color reallyDark: "#1f1f1f"
    property color dark: "#262626"
    property color reallyLight: "#e7e7e7"
    property color light: "#e0e0e0"
    property color textColor: lightMode ? dark : light
    property color accent: "#3d7bd9"

    color: lightMode ? reallyLight : reallyDark

    palette.window: color
    palette.windowText: textColor
    palette.base: lightMode ? "#ffffff" : "#2b2b2b"
    palette.text: textColor
    palette.button: lightMode ? "#d6d6d6" : "#333333"
    palette.buttonText: textColor
    palette.brightText: textColor   // teksten på fanen som ikke er valgt
    palette.mid: lightMode ? "#bdbdbd" : "#444444"
    palette.dark: lightMode ? "#c4c4c4" : "#151515"
    palette.highlight: accent
    palette.highlightedText: "#ffffff"
    palette.placeholderText: lightMode ? "#7a7a7a" : "#9a9a9a"

    Component.onCompleted: JokeController.fetchRandom()

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            Label {
                Layout.fillWidth: true
                text: qsTr("Dad jokes")
                color: window.textColor
                font.pixelSize: 20
                font.bold: true
            }

            BusyIndicator {
                running: JokeController.loading
                implicitWidth: 28
                implicitHeight: 28
            }

            AppButton {
                text: window.lightMode ? qsTr("☽  Dark mode") : qsTr("☼  Light mode")
                onClicked: window.lightMode = !window.lightMode
            }
        }

        TabBar {
            id: tabs
            Layout.fillWidth: true

            TabButton { text: qsTr("Tilfeldig") }
            TabButton { text: qsTr("Søk") }
        }

        Label {
            Layout.fillWidth: true
            text: JokeController.errorMessage
            visible: text !== ""
            color: "red"
            wrapMode: Text.WordWrap
        }

        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: tabs.currentIndex

            ColumnLayout {
                spacing: 12

                // Kortet ligger i JokeCard.qml. Her kobles det til kontrolleren.
                JokeCard {
                    Layout.fillWidth: true
                    setup: JokeController.setup
                    punchline: JokeController.punchline
                    punchlineVisible: JokeController.punchlineVisible
                    jokeId: JokeController.jokeId
                    textColor: window.textColor
                }

                RowLayout {
                    Layout.alignment: Qt.AlignHCenter
                    spacing: 12

                    AppButton {
                        text: qsTr("Ny vits")
                        enabled: !JokeController.loading
                        onClicked: JokeController.fetchRandom()
                    }
                    AppButton {
                        text: qsTr("Punchline")
                        enabled: !JokeController.loading
                                 && !JokeController.punchlineVisible
                                 && JokeController.punchline !== ""
                        onClicked: JokeController.showPunchline()
                    }
                }

                Item { Layout.fillHeight: true }
            }

            ColumnLayout {
                spacing: 8

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 8

                    TextField {
                        id: searchField
                        Layout.fillWidth: true
                        placeholderText: qsTr("Søk etter vitser …")
                        enabled: !JokeController.loading
                        onAccepted: JokeController.search(text)
                    }
                    AppButton {
                        text: qsTr("Søk")
                        enabled: !JokeController.loading
                        onClicked: JokeController.search(searchField.text)
                    }
                    AppButton {
                        text: qsTr("Oppdater")
                        enabled: !JokeController.loading && JokeController.totalPages > 0
                        onClicked: JokeController.refresh()
                    }
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 8

                    ComboBox {
                        Layout.fillWidth: true
                        model: [qsTr("Standard rekkefølge"), qsTr("A–Å"), qsTr("Kortest først")]
                        currentIndex: JokeController.sortMode
                        onActivated: (index) => JokeController.setSortMode(index)
                    }
                    ComboBox {
                        model: [10, 20, 30]
                        currentIndex: model.indexOf(JokeController.pageSize)
                        displayText: qsTr("%1 per side").arg(currentText)
                        onActivated: (index) => JokeController.setPageSize(model[index])
                    }
                }

                // Raden ligger i StatsRow.qml. Her kobles den til kontrolleren.
                StatsRow {
                    Layout.fillWidth: true
                    visible: JokeController.totalPages > 0
                    currentPage: JokeController.currentPage
                    totalPages: JokeController.totalPages
                    totalJokes: JokeController.totalJokes
                    searchTerm: JokeController.searchTerm
                    isEmpty: JokeController.isEmpty
                    busy: JokeController.loading
                    textColor: window.textColor
                    onPreviousClicked: JokeController.previousPage()
                    onNextClicked: JokeController.nextPage()
                }

                ListView {
                    id: resultList
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    spacing: 4
                    model: JokeController.model

                    // Hver rad ligger i JokeDelegate.qml. Her kobles den til kontrolleren.
                    delegate: JokeDelegate {
                        id: row
                        width: ListView.view.width
                        selected: JokeController.selectedJoke.id === row.jokeId
                        textColor: window.textColor
                        accentColor: window.accent
                        onClicked: (rowIndex) => JokeController.select(rowIndex)
                    }
                }

                // Panelet ligger i DetailPanel.qml. Her kobles det til kontrolleren.
                DetailPanel {
                    Layout.fillWidth: true
                    visible: !!JokeController.selectedJoke.id
                    joke: JokeController.selectedJoke
                    textColor: window.textColor
                    accentColor: window.accent
                    onCloseClicked: JokeController.select(-1)
                }
            }
        }
    }
}
