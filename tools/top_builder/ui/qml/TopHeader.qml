import QtQuick
import QtQuick.Layouts

RowLayout {
  id: bar
  property string topName: ""
  property string topNameError: ""
  property var recentFiles: []
  signal topNameEdited(string value)
  signal folderRequested()
  signal recentChosen(string path)

  z: 50
  spacing: 12

  Text {
    text: "Top Gen"
    color: Theme.textMain
    font.pixelSize: 20
    font.bold: true
  }
  Text {
    text: "su*.xlsx · 다중 인스턴스 · bus[7:0] → Top Verilog-2001"
    color: Theme.accent
    font.pixelSize: 13
  }
  Item { Layout.fillWidth: true }
  RecentMenu {
    entries: bar.recentFiles
    onChosen: function (path) { bar.recentChosen(path) }
  }
  ModuleField {
    Layout.preferredWidth: 230
    Layout.alignment: Qt.AlignVCenter
    text: bar.topName
    errorText: bar.topNameError
    onEdited: function (value) { bar.topNameEdited(value) }
  }
  PillButton {
    text: "폴더 열기"
    iconSource: "icons/folder_open.svg"
    tip: "su<숫자>_<모듈명>.xlsx 폴더 열기"
    highlight: true
    onClicked: bar.folderRequested()
  }
}
