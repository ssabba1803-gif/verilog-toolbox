import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
  id: row
  required property string address
  required property string bitSignal
  required property string dec
  required property string reset
  required property string access
  required property string accessHelp

  height: Math.max(30, signalLabel.implicitHeight + 12)
  radius: 8
  color: "#0AFFFFFF"

  ToolTip.visible: accessHover.containsMouse
  ToolTip.text: row.access + " — " + row.accessHelp

  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 6
    anchors.rightMargin: 6
    spacing: 8
    Text {
      text: row.address
      color: Theme.accent
      font.pixelSize: 12
      font.family: Theme.mono
      Layout.preferredWidth: 36
    }
    Text {
      id: signalLabel
      text: row.bitSignal
      color: Theme.textMain
      font.pixelSize: 12
      font.family: Theme.mono
      wrapMode: Text.WrapAnywhere
      Layout.fillWidth: true
    }
    Text {
      text: row.dec
      color: Theme.textBody
      font.pixelSize: 12
      font.family: Theme.mono
      Layout.preferredWidth: 36
      horizontalAlignment: Text.AlignRight
    }
    Text {
      text: row.reset
      color: Theme.accent
      font.pixelSize: 12
      font.family: Theme.mono
      Layout.preferredWidth: 54
    }
    Text {
      text: row.access
      color: row.access === "W1C" || row.access === "RC"
          ? Theme.warn : Theme.textBody
      font.pixelSize: 12
      font.family: Theme.mono
      Layout.preferredWidth: 48
      horizontalAlignment: Text.AlignHCenter
    }
  }
  MouseArea {
    id: accessHover
    anchors.fill: parent
    hoverEnabled: true
    acceptedButtons: Qt.NoButton
  }
}
