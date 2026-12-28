import QtQuick

// 원문 코드 뷰: 줄 번호 + 신호 토큰(클릭 추적), 가상화로 큰 파일도 가볍다.
Rectangle {
  id: view
  property var lines: []

  radius: 8
  color: "#0AFFFFFF"
  border.width: 1
  border.color: "#22FFFFFF"
  clip: true

  ListView {
    id: codeList
    anchors.fill: parent
    anchors.margins: 6
    clip: true
    spacing: 0
    flickableDirection: Flickable.HorizontalAndVerticalFlick
    boundsBehavior: Flickable.StopAtBounds
    model: view.lines
    delegate: Rectangle {
      width: Math.max(codeList.width, lineRow.implicitWidth + 12)
      height: 22
      color: index % 2 === 0 ? "#08FFFFFF" : "transparent"
      Row {
        id: lineRow
        anchors.left: parent.left
        anchors.leftMargin: 4
        spacing: 0
        Text {
          width: 34
          text: modelData.n
          color: "#5B6470"
          font.family: Theme.mono
          font.pixelSize: 12
          horizontalAlignment: Text.AlignRight
        }
        Item { width: 10; height: 1 }
        Repeater {
          model: modelData.segs
          delegate: StCodeToken {
            segText: modelData.t || ""
            signalName: modelData.s || ""
            onPicked: function (name) { signalTracer.pickSignal(name) }
          }
        }
      }
    }
  }
}
