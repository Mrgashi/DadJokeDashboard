import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic
import PendlerDashboard


ApplicationWindow {
    id: window
    width: 640
    height: 480
    minimumWidth: 200
    minimumHeight: 250
    visible: true
    title: qsTr("Pendler Dashboard")
    property bool lightMode: Application.styleHints.colorScheme === Qt.Light
    property color reallyDark: "#1f1f1f"
    property color dark: "#262626"
    property color reallyLight: "#e7e7e7"
    property color light: "#e0e0e0"

    function clock(isoTime) {
        return new Date(isoTime).toLocaleTimeString(Qt.locale(), "HH:mm")
    }

    ApiClient {
        id: api
        onTripsReceived: (tripPatterns) => {
            tripList.model = tripPatterns
            statusLabel.text = ""
        }
        onErrorOccurred: (url, message) => statusLabel.text = qsTr("Feil: ") + message
    }

    Component.onCompleted: api.fetchTrips("NSR:StopPlace:59616", "NSR:StopPlace:59872", 5)

    GridLayout {
        id: grid
        columns: width < 400 ? 1 : 2
        rowSpacing: 0
        columnSpacing: 0
        anchors.fill: parent

        Rectangle {
            id: rectangle1
            color: window.lightMode ? window.reallyLight : window.reallyDark
            Layout.fillHeight: true
            Layout.fillWidth: true

            ColumnLayout {
                anchors.fill: parent
                Layout.alignment: Qt.AlignHCenter | Qt.AlignTop

                Label {
                    text: qsTr("Asker stasjon \u2192 Oslo S")
                    color: window.lightMode ? window.dark : window.light
                    font.pixelSize: 20
                    font.bold: true
                    Layout.margins: 16
                }

                ListView {
                    id: tripList
                    clip: true
                    spacing: 8
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Layout.leftMargin: 16
                    Layout.rightMargin: 16

                    delegate: Label {
                        required property var modelData
                        width: ListView.view.width
                        color: window.lightMode ? window.dark : window.light
                        text: {
                            const lines = modelData.legs
                                .filter(leg => leg.line)
                                .map(leg => leg.line.publicCode)
                                .join(", ")
                            return window.clock(modelData.expectedStartTime) + " \u2192 "
                                 + window.clock(modelData.expectedEndTime)
                                 + "  (" + Math.round(modelData.duration / 60) + " min)  " + lines
                        }
                    }
                }

                Label {
                    id: statusLabel
                    color: window.lightMode ? window.dark : window.light
                    text: qsTr("Henter avganger\u2026")
                    visible: text !== ""
                    Layout.margins: 16
                }
            }
        }

        Rectangle {
            id: rectangle2
            color: window.lightMode ? window.light : window.dark
            Layout.fillHeight: true
            Layout.fillWidth: true

            ColumnLayout {
                anchors.fill: parent
                Layout.alignment: Qt.AlignHCenter | Qt.AlignTop

                Button {
                    id: button1
                    text: window.lightMode ? qsTr("\u263D  Dark mode")
                                           : qsTr("\u263C  Light mode")
                    Layout.bottomMargin: 16
                    Layout.alignment: Qt.AlignHCenter | Qt.AlignBottom

                    contentItem: Text {
                        text: button1.text
                        color: window.lightMode ? window.light : window.dark
                        font: button1.font
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    background: Rectangle {
                        implicitWidth: 120
                        implicitHeight: 36
                        radius: 8
                        color: window.lightMode ? window.dark : window.light
                    }

                    onClicked: window.lightMode = !window.lightMode
                }
            }
        }
    }

}
