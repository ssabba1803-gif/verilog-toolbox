import QtQuick

// 자동완성 후보 칩 하나. 누르면 그 신호를 바로 추적한다.
Rectangle {
  id: chip
  property string text: ""
  signal chosen(string name)

  height: 24
  radius: 8
  color: area.containsMouse ? "#26E03E63" : "#14FFFFFF"
  border.width: 1
  border.color: "#28FFFFFF"

  Text {
    anchors.centerIn: parent
    leftPadding: 8
    rightPadding: 8
    text: chip.text
    color: Theme.textBody
    font.pixelSize: 11
    font.family: Theme.mono
  }
  MouseArea {
    id: area
    anchors.fill: parent
    hoverEnabled: true
    cursorShape: Qt.PointingHandCursor
    onClicked: signalTracer.trace(chip.text)
  }
}
