import QtQuick

// 코드 한 토큰. 신호 인덱스에 있는 이름은 강조 표시하고 클릭 시 추적한다.
Item {
  id: tok
  property string segText: ""
  property string signalName: ""
  signal picked(string name)

  width: label.implicitWidth
  height: 22

  Text {
    id: label
    text: tok.segText
    color: tok.signalName.length > 0 ? Theme.accent : Theme.textBody
    font.family: Theme.mono
    font.pixelSize: 13
    font.bold: tok.signalName.length > 0
    font.underline: tok.signalName.length > 0
  }
  MouseArea {
    anchors.fill: parent
    enabled: tok.signalName.length > 0
    hoverEnabled: true
    cursorShape: Qt.PointingHandCursor
    onClicked: tok.picked(tok.signalName)
  }
}
