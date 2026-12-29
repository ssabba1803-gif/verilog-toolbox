import QtQuick
import QtQuick.Layouts

// Memory Wrapper Generator 상단: 제목 + 부제 + 최근 파일 + 열기/템플릿 버튼.
RowLayout {
  id: bar
  property var recentFiles: []
  signal openExcelRequested()
  signal templateRequested()
  signal convertRequested()
  signal recentChosen(string path)

  z: 50
  spacing: 8

  ColumnLayout {
    spacing: 1
    Text {
      text: "Mem Wrap Gen"
      color: Theme.textMain
      font.pixelSize: 20
      font.bold: true
    }
    Text {
      text: "`ifdef FPGA_MEM · Xilinx IP ↔ Verilog 래퍼 생성"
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
    text: "Excel(.xlsx) 열기"
    iconSource: "icons/excel.svg"
    tip: "메모리 설정 Excel(.xlsx) 열기"
    highlight: true
    onClicked: bar.openExcelRequested()
  }
  PillButton {
    text: "템플릿 다운로드"
    iconSource: "icons/download.svg"
    tip: "5종 메모리 예시 Excel 템플릿 받기"
    onClicked: bar.templateRequested()
  }
  PillButton {
    text: ".hex ↔ .coe 변환"
    iconSource: "icons/swap.svg"
    tip: "초기값 파일 .hex ↔ .coe 변환"
    onClicked: bar.convertRequested()
  }
}
