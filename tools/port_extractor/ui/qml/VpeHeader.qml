import QtQuick
import QtQuick.Layouts

// Port Extractor 상단: 제목 + 최근 파일 + 버전 비교 + 설정.
RowLayout {
  id: bar
  property var recentFiles: []
  signal compareRequested()
  signal settingsRequested()
  signal recentChosen(string path)

  z: 50
  spacing: 8
  Text {
    text: "Verilog → Excel"
    color: Theme.textMain
    font.pixelSize: 18
    font.bold: true
    Layout.fillWidth: true
  }
  RecentMenu {
    entries: bar.recentFiles
    onChosen: function (path) { bar.recentChosen(path) }
  }
  PillButton { text: "버전 비교"; onClicked: bar.compareRequested() }
  IconButton { glyph: "⚙"; onClicked: bar.settingsRequested() }
}
