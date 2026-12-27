import QtQuick

Rectangle {
  id: btn
  property string text: ""
  property bool highlight: false
  signal clicked()

  implicitWidth: label.implicitWidth + 24
  implicitHeight: 32
  radius: Theme.pill
  color: highlight ? Theme.accentStrong : "#18FFFFFF"
  border.width: highlight ? 0 : 1
  border.color: "#30FFFFFF"

  Text {
    id: label
    anchors.centerIn: parent
    text: btn.text
    color: btn.highlight ? Theme.accentDark : Theme.textMain
    font.pixelSize: 12
    font.bold: btn.highlight
  }
  MouseArea {
    anchors.fill: parent
    cursorShape: Qt.PointingHandCursor
    onClicked: btn.clicked()
  }
}
