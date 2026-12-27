import QtQuick
import QtQuick.Layouts

// 연 파일 이름 + 모듈명·메모리 종류 + 상태 한 줄.
GlassPanel {
  id: bar
  property string fileName: ""
  property string moduleName: ""
  property string memoryType: ""
  property int depth: 0
  property int dataWidth: 0
  property string statusText: ""

  implicitHeight: 48

  RowLayout {
    anchors.fill: parent
    anchors.margins: 10
    spacing: 10
    Text {
      text: bar.fileName
      color: Theme.textMain
      font.pixelSize: 13
      font.bold: true
      elide: Text.ElideMiddle
      Layout.preferredWidth: 190
    }
    Text {
      visible: bar.moduleName.length > 0
      text: bar.moduleName + " · " + bar.memoryType
            + (bar.depth > 0 ? " · " + bar.depth + "×" + bar.dataWidth : "")
      color: Theme.accent
      font.family: Theme.mono
      font.pixelSize: 12
    }
    Text {
      text: bar.statusText
      color: Theme.textDim
      font.pixelSize: 12
      elide: Text.ElideRight
      Layout.fillWidth: true
    }
  }
}
