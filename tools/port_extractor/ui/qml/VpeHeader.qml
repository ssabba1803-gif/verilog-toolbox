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
      text: "Port Ext"
      color: Theme.textMain
      font.pixelSize: 18
      font.bold: true
    }
    Text {
      text: "Verilog → Excel 포트 추출"
      color: Theme.textBody
      font.pixelSize: 12
    }
  }
  Item { Layout.fillWidth: true }
  PillButton { text: "설정"; tip: "define · parameter 고급 설정"
    onClicked: bar.settingsRequested() }
}
