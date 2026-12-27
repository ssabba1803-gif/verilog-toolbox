import QtQuick
import QtQuick.Layouts

// 연 파일 이름(강조) + 상태 한 줄.
GlassPanel {
  id: bar
  property string fileName: ""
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
      Layout.preferredWidth: 230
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
