import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
  id: row
  required property string direction
  required property string bitDepth
  required property string name
  required property string comment
  required property string status
  required property bool widthKnown
  required property string topNet
  required property string topType
  required property string connectedTo
  required property string checkNote
  property bool selected: false
  signal toggled()

  height: 34
  radius: 8
  color: selected ? "#22FFFFFF"
      : (row.checkNote.length > 0 ? "#33FFD54F" : "#0AFFFFFF")

  MouseArea {
    id: hover
    anchors.fill: parent
    acceptedButtons: Qt.NoButton
    hoverEnabled: true
  }
  // 폭 미확정 사유(status)와 포트 설명 주석을 마우스 올림으로 보여 준다.
  ToolTip.visible: hover.containsMouse &&
                    (row.comment.length > 0 || row.status.length > 0)
  ToolTip.delay: 350
  ToolTip.text: row.status.length > 0
      ? (row.comment.length > 0 ? row.status + "\n" + row.comment : row.status)
      : row.comment

  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 4
    spacing: 6
    Rectangle {
      width: 18
      height: 18
      radius: 5
      border.color: "#55FFFFFF"
      color: row.selected ? Theme.accent : "transparent"
      MouseArea {
        anchors.fill: parent
        onClicked: row.toggled()
      }
    }
    Text {
      text: row.direction; color: Theme.textBody; font.pixelSize: 12
      Layout.preferredWidth: 60; elide: Text.ElideRight
    }
    Text {
      text: row.bitDepth; font.pixelSize: 12
      color: row.widthKnown ? Theme.textMain : Theme.warn
      Layout.preferredWidth: 52; elide: Text.ElideRight
    }
    Text {
      text: row.name; color: Theme.textMain; font.pixelSize: 12
      Layout.fillWidth: true; elide: Text.ElideRight
    }
    Text {
      text: row.topNet; color: Theme.textMain; font.pixelSize: 12
      Layout.preferredWidth: 88; elide: Text.ElideRight
    }
    Text {
      text: row.topType; color: Theme.textBody; font.pixelSize: 12
      Layout.preferredWidth: 52; elide: Text.ElideRight
    }
    Text {
      text: row.connectedTo; color: Theme.accent; font.pixelSize: 12
      Layout.preferredWidth: 82; elide: Text.ElideRight
    }
    Text {
      text: row.checkNote; color: Theme.warn; font.pixelSize: 11
      Layout.preferredWidth: 190; elide: Text.ElideRight
    }
    Text {
      text: row.status.length > 0 ? "▲" : ""
      color: Theme.warn
      font.pixelSize: 12
      Layout.preferredWidth: 16
    }
  }
}
