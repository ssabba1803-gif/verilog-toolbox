import QtQuick

// 흰 캔버스 위 블록도/포트 표 전환 탭 칩.
Rectangle {
  id: chip
  property string label: ""
  property bool active: false
  signal tapped()

  width: 62
  height: 26
  radius: Theme.radiusChip
  color: chip.active ? "#EDE9FE" : "#F1F5F9"
  border.width: 1
  border.color: chip.active ? Theme.accentStrong : "#E2E8F0"

  Text {
    anchors.centerIn: parent
    text: chip.label
    font.pixelSize: 11
    font.bold: chip.active
    color: chip.active ? "#5B21B6" : "#475569"
  }
  MouseArea {
    anchors.fill: parent
    cursorShape: Qt.PointingHandCursor
    onClicked: chip.tapped()
  }
}
