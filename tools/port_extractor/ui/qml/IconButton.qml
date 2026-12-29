import QtQuick

Rectangle {
  id: btn
  property string glyph: "?"
  signal clicked()

  width: 36
  height: 36
  radius: Theme.radiusChip
  color: area.containsMouse ? "#20FFFFFF" : "#14FFFFFF"
  border.width: 1
  border.color: area.containsMouse ? Theme.accentStrong : "#2A2D3D"

  Text {
    anchors.centerIn: parent
    text: btn.glyph
    color: Theme.textMain
    font.pixelSize: 15
  }
  MouseArea {
    id: area
    anchors.fill: parent
    hoverEnabled: true
    cursorShape: Qt.PointingHandCursor
    onClicked: btn.clicked()
  }
}
