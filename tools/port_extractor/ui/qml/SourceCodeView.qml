import QtQuick
import QtQuick.Controls

// 줄 번호 + 강조 줄이 있는 읽기 전용 코드 목록(지정 줄로 스크롤).
Flickable {
  id: flick
  property var lines: []
  property int firstHit: 0
  property string monoFont: "DejaVu Sans Mono"

  clip: true
  contentWidth: width
  contentHeight: codeCol.height
  boundsBehavior: Flickable.StopAtBounds
  ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }
  function centerHit() {
    flick.contentY = Math.max(0, flick.firstHit * 20 - 100)
  }
  onLinesChanged: Qt.callLater(flick.centerHit)

  Column {
    id: codeCol
    width: flick.width
    Repeater {
      model: flick.lines
      delegate: Rectangle {
        width: codeCol.width; height: 20
        color: modelData.hit ? "#33FBBF24" : "transparent"
        Row {
          anchors.fill: parent
          Text {
            width: 38; height: 20
            horizontalAlignment: Text.AlignRight
            verticalAlignment: Text.AlignVCenter
            text: modelData.no
            color: modelData.hit ? Theme.warn : Theme.textDim
            font.pixelSize: 12; font.family: flick.monoFont
          }
          Text {
            width: codeCol.width - 44; height: 20
            verticalAlignment: Text.AlignVCenter
            text: modelData.text
            color: Theme.textMain
            font.pixelSize: 12; font.family: flick.monoFont
            elide: Text.ElideRight
          }
        }
      }
    }
  }
}
