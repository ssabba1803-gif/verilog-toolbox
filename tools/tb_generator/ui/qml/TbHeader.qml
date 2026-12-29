import QtQuick
import QtQuick.Layouts

// TB Generator 상단: 제목 + 한 줄 설명 + 최근 파일 + 열기 버튼 2개.
RowLayout {
  id: bar
  property var recentFiles: []
  signal openVerilogRequested()
  signal openExcelRequested()
  signal recentChosen(string path)

  z: 50
  spacing: 10

  ColumnLayout {
    spacing: 1
    Text {
      text: "TB Gen"
      color: Theme.textMain
      font.pixelSize: 20
      font.bold: true
    }
    Text {
      text: "테스트벤치 틀 자동 생성 — .v 또는 Port Extractor .xlsx"
      color: Theme.accent
      font.pixelSize: 12
    }
  }
  Item { Layout.fillWidth: true }
  RecentMenu {
    entries: bar.recentFiles
    onChosen: function (path) { bar.recentChosen(path) }
  }
  PillButton {
    text: "Verilog(.v) 열기"
    iconSource: "icons/file.svg"
    tip: "Verilog(.v/.sv) 파일 열기"
    onClicked: bar.openVerilogRequested()
  }
  PillButton {
    text: "Excel(.xlsx) 열기"
    iconSource: "icons/excel.svg"
    tip: "Port Extractor 5열 Excel 열기"
    highlight: true
    onClicked: bar.openExcelRequested()
  }
}
