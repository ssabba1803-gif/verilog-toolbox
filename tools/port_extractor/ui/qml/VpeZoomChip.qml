import QtQuick
import QtQuick.Controls

// 흰 캔버스 위 작은 확대/축소 칩(− · % · +).
Rectangle {
  id: chip
  property string label: ""
  property bool wide: false
  property bool active: true
  property string tip: ""
  signal tapped()

  width: wide ? 48 : 26
  height: 24
  radius: Theme.radiusChip
  color: area.containsMouse && active ? "#E2E8F0" : "#F1F5F9"
  border.width: 1
  border.color: "#E2E8F0"
  opacity: active ? 1.0 : 0.45

  ToolTip.visible: chip.tip.length > 0 && area.containsMouse
  ToolTip.delay: 350
  ToolTip.text: chip.tip

  Text {
    anchors.centerIn: parent
    text: chip.label
    color: "#334155"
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
