import QtQuick
import QtQuick.Layouts

// Hierarchy Extractor 상단: 제목 + 부제 + 최근 목록 + 열기 버튼 3종.
RowLayout {
  id: bar
  property var recentFiles: []
  signal folderRequested()
  signal filelistRequested()
  signal filesRequested()
  signal recentChosen(string path)

  z: 50
  spacing: 8

  ColumnLayout {
    spacing: 1
    Text {
      text: "Hier Tree"
      color: Theme.textMain
      font.pixelSize: 20
      font.bold: true
    }
    Text {
      text: "폴더·.f → 전체 계층 Excel · 문법 검사 .txt"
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
    text: "폴더 열기"
    iconSource: "icons/folder_open.svg"
    tip: "RTL 폴더 전체 계층 추출"
    highlight: true
    onClicked: bar.folderRequested()
  }
  PillButton {
    text: ".f 열기"
    iconSource: "icons/file.svg"
    tip: "filelist(.f) 파일로 열기"
    onClicked: bar.filelistRequested()
  }
  PillButton {
    text: "파일 선택"
    iconSource: "icons/file_plus.svg"
    tip: "Verilog(.v/.sv) 파일 직접 선택"
    onClicked: bar.filesRequested()
  }
}
