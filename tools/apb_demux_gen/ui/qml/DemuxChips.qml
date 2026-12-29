import QtQuick

// SubTop 필터 칩: 전체 N + SubTop별 N. 누르면 오른쪽 연결도가 즉시 전환.
Flow {
  id: flow
  property var chips: []
  property string active: ""
  signal picked(string key)
  spacing: 6

  Repeater {
    model: flow.chips
    delegate: Rectangle {
      id: chip
      readonly property bool on: modelData.key === flow.active
      width: label.implicitWidth + 22
      height: 26
      radius: Theme.radiusChip
      color: chip.on ? Theme.accentTint
          : (area.containsMouse ? "#1E2130" : "transparent")
      border.width: 1
      border.color: chip.on ? Theme.accent : Theme.borderMid

      Text {
        id: label
        anchors.centerIn: parent
        text: modelData.label + " " + modelData.count
        color: chip.on ? Theme.accent : Theme.textBody
        font.pixelSize: 12
        font.bold: chip.on
      }
      MouseArea {
        id: area
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: flow.picked(modelData.key)
      }
    }
  }
}
