import QtQuick
import QtQuick.Layouts

// 바이패스 모듈 빌더 상단: 제목 + 부제 + 최근 파일 + 열기/템플릿 버튼.
RowLayout {
  id: bar
  property var recentFiles: []
  signal openVerilogRequested()
  signal openExcelRequested()
  signal templateRequested()
  signal recentChosen(string path)

  z: 50
  spacing: 8

  ColumnLayout {
    spacing: 1
    Text {
      text: "바이패스 모듈 빌더"
      color: Theme.textMain
      font.pixelSize: 20
      font.bold: true
    }
    Text {
      text: "지정 포트 직결 · PREADY=1 · 나머지 0 대체 모듈 생성"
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
    onClicked: bar.openVerilogRequested()
  }
  PillButton {
    text: "Excel(.xlsx) 열기"
    highlight: true
    onClicked: bar.openExcelRequested()
  }
  PillButton {
    text: "템플릿 다운로드"
    onClicked: bar.templateRequested()
  }
}
