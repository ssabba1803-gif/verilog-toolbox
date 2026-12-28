import QtQuick

// 미리보기 헤더의 작은 확대/축소 칩(− · % · +).
Rectangle {
  id: chip
  property string label: ""
  property bool wide: false
  property bool active: true
  signal tapped()

  width: wide ? 46 : 24
  height: 22
  radius: 6
  color: area.containsMouse && active ? "#22FFFFFF" : "#14FFFFFF"
  border.width: 1
  border.color: "#24FFFFFF"
  opacity: active ? 1.0 : 0.4

  Text {
    anchors.centerIn: parent
    text: chip.label
    color: Theme.textMain
    font.pixelSize: 11
    font.bold: chip.wide
  }
  MouseArea {
    id: area
    anchors.fill: parent
    hoverEnabled: true
    enabled: chip.active
    cursorShape: Qt.PointingHandCursor
    onClicked: chip.tapped()
  }
}
