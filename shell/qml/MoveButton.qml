import QtQuick

// 사이드바 항목의 ↑/↓ 순서 이동 버튼.
Rectangle {
  id: btn
  property string glyph: "↑"
  property string tip: ""
  property bool active: true
  signal clicked()

  width: 22
  height: 22
  radius: 6
  color: area.containsMouse ? "#55A50034" : "#22FFFFFF"
  opacity: active ? 1.0 : 0.3
  border.width: 1
  border.color: active ? "#66FFFFFF" : "#22FFFFFF"

  Text {
    anchors.centerIn: parent
    text: btn.glyph
    color: Theme.textMain
    font.pixelSize: 12
  }
  MouseArea {
    id: area
    anchors.fill: parent
    enabled: btn.active
    hoverEnabled: true
    cursorShape: Qt.PointingHandCursor
    onClicked: btn.clicked()
  }
}
