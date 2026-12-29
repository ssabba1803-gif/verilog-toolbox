import QtQuick
import QtQuick.Layouts

RowLayout {
  id: bar
  property string moduleName: ""
  property string moduleError: ""
  property var recentFiles: []
  signal moduleEdited(string value)
  signal templateRequested()
  signal compareRequested()
  signal recentChosen(string path)

  z: 50
  spacing: 10

  Text {
    text: "APB Reg Gen"
    color: Theme.textMain
    font.pixelSize: 20
    font.bold: true
  }
  Text {
    text: "APB4 · PSTRB[3:0] · Verilog-2001"
    color: Theme.accent
    font.pixelSize: 13
  }
  Item { Layout.fillWidth: true }
  RecentMenu {
    entries: bar.recentFiles
    onChosen: function (path) { bar.recentChosen(path) }
  }
  PillButton {
    text: "맵 비교"
    iconSource: "icons/compare.svg"
    tip: "두 Excel 맵 비교"
    onClicked: bar.compareRequested()
  }
  ModuleField {
    Layout.preferredWidth: 200
    Layout.alignment: Qt.AlignVCenter
    text: bar.moduleName
    errorText: bar.moduleError
    onEdited: function (value) { bar.moduleEdited(value) }
  }
  PillButton {
    text: "템플릿 다운로드"
    iconSource: "icons/download.svg"
    tip: "2시트 Excel 템플릿 받기"
    highlight: true
    onClicked: bar.templateRequested()
  }
}
