import QtQuick
import QtQuick.Layouts

// 연 파일 이름 + 모듈명·메모리 종류 + 상태 한 줄(프레임 없는 컴팩트 행).
Item {
  id: bar
  property string fileName: ""
  property string moduleName: ""
  property string memoryType: ""
  property int depth: 0
  property int dataWidth: 0
  property string statusText: ""

  implicitHeight: 22

  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 2
    spacing: 10
    Text {
      text: bar.fileName
      color: Theme.textMain
      font.pixelSize: 12
      font.bold: true
      elide: Text.ElideMiddle
      Layout.maximumWidth: 220
    }
    Text {
      visible: bar.moduleName.length > 0
      text: bar.moduleName + " · " + bar.memoryType
            + (bar.depth > 0 ? " · " + bar.depth + "×" + bar.dataWidth : "")
      color: Theme.accent
      font.family: Theme.mono
      font.pixelSize: 11
    }
    Text {
      text: bar.statusText
      color: Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideRight
      Layout.fillWidth: true
    }
  }
}
