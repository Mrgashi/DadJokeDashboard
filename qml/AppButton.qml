import QtQuick
import QtQuick.Controls.Basic

// Button som skal brukes i appen
Button {
    id: control
    opacity: enabled ? 1 : 0.4

    contentItem: Text {
        text: control.text
        font: control.font
        color: control.palette.buttonText
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }

    background: Rectangle {
        implicitWidth: 88
        implicitHeight: 36
        radius: 8
        color: control.down ? control.palette.mid : "transparent"
        border.color: control.palette.buttonText
    }
}
