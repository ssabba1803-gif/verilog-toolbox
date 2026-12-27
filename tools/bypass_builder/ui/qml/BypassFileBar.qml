import QtQuick
import QtQuick.Layouts

// 연 파일 이름 + 원본 모듈 → 바이패스 모듈 + 상태 한 줄.
GlassPanel {
  id: bar
  property string fileName: ""
  property string moduleName: ""
  property string outputName: ""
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
      Layout.preferredWidth: 220
    }
    Text {
      visible: bar.moduleName.length > 0
      text: bar.moduleName + " → " + bar.outputName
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
