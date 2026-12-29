import QtQuick

Rectangle {
  id: badge
  property string label: ""
  property color tone: Theme.textDim
  radius: 8
  implicitHeight: 22
  implicitWidth: text.implicitWidth + 14
  color: "#22FFFFFF"
  border.width: 1
  border.color: badge.tone
  Text {
    id: text
    anchors.centerIn: parent
    text: badge.label
    color: badge.tone
    font.pixelSize: 11
    font.bold: true
  }
}
