import QtQuick
import QtQuick.Layouts

// Port Extractor 상단: 제목 + 도구 이름 + 설정.
RowLayout {
  id: bar
  signal settingsRequested()

  z: 50
  spacing: 8
  ColumnLayout {
    spacing: 1
    Text {
      text: "Port Extractor"
      color: Theme.textMain
      font.pixelSize: 18
      font.bold: true
    }
    Text {
      text: "Verilog → Excel 포트 추출"
      color: Theme.accent
      font.pixelSize: 11
    }
  }
  Item { Layout.fillWidth: true }
  IconButton { glyph: "⚙"; onClicked: bar.settingsRequested() }
}
