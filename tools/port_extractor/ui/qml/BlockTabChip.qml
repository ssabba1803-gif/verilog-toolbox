import QtQuick

// 블록도/포트 표 전환 탭 칩.
Rectangle {
  id: chip
  property string label: ""
  property bool active: false
  signal tapped()

  width: 62
  height: 24
  radius: 7
  color: chip.active ? "#33A50034" : "#1AFFFFFF"
  border.width: 1
  border.color: chip.active ? "#99E03E63" : "#44FFFFFF"

  Text {
    anchors.centerIn: parent
    text: chip.label
    font.pixelSize: 11
    color: chip.active ? Theme.textMain : "#E5E7EB"
  }
  MouseArea {
    anchors.fill: parent
    cursorShape: Qt.PointingHandCursor
    onClicked: chip.tapped()
  }
}
