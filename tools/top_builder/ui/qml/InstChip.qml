import QtQuick

// 작은 켜짐/꺼짐 칩 버튼. 켜지면 초록 테두리와 ● 표시.
Rectangle {
  id: chip
  property string text: ""
  property bool checked: false
  property bool dimmed: false
  signal toggled(bool value)

  implicitHeight: 24
  implicitWidth: label.implicitWidth + 18
  radius: 12
  color: chip.checked ? "#268B5CF6" : "#10FFFFFF"
  border.width: 1
  border.color: chip.checked ? Theme.accent : "#30FFFFFF"
  opacity: chip.dimmed ? 0.45 : 1.0

  Text {
    id: label
    anchors.centerIn: parent
    text: (chip.checked ? "● " : "○ ") + chip.text
    color: chip.checked ? Theme.accent : Theme.textBody
    font.pixelSize: 11
  }
  MouseArea {
    anchors.fill: parent
    enabled: !chip.dimmed
    cursorShape: Qt.PointingHandCursor
    onClicked: chip.toggled(!chip.checked)
  }
}
