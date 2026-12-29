import QtQuick
import QtQuick.Layouts

// 상단 한 줄: Mem Wrap Gen · *.xlsx → *.v / *.tcl · 아이콘 3종 ·
// 최근 파일 · 연 파일 경로. (Port Ext / Top Gen 헤더 패밀리룩)
RowLayout {
  id: bar
  property var recentFiles: []
  property string pathText: ""
  signal openExcelRequested()
  signal templateRequested()
  signal convertRequested()
  signal recentChosen(string path)

  z: 50
  spacing: 6

  Text {
    text: "Mem Wrap Gen"
    color: Theme.textMain
    font.pixelSize: 18
    font.bold: true
  }
  Text {
    text: "*.xlsx → *.v / *.tcl"
    color: Theme.textDim
    font.pixelSize: 11
    Layout.alignment: Qt.AlignBottom
    Layout.bottomMargin: 2
    Layout.rightMargin: 4
  }
  HeaderIconButton {
    objectName: "memTemplateButton"
    iconSource: "icons/excel_template.svg"
    tip: "5종 메모리 예시 Excel 템플릿 다운로드"
    onClicked: bar.templateRequested()
  }
  HeaderIconButton {
    objectName: "memOpenButton"
    iconSource: "icons/excel_open.svg"
    tip: "메모리 설정 Excel(.xlsx) 열기"
    onClicked: bar.openExcelRequested()
  }
  HeaderIconButton {
    objectName: "memConvertButton"
    iconSource: "icons/swap.svg"
    tip: "초기값 파일 .hex ↔ .coe 변환"
    onClicked: bar.convertRequested()
  }
  Rectangle {
    width: 1
    height: 18
    color: Theme.borderMid
    Layout.leftMargin: 2
    Layout.rightMargin: 2
  }
  RecentMenu {
    entries: bar.recentFiles
    onChosen: function (path) { bar.recentChosen(path) }
  }
  Item {
    Layout.fillWidth: true
    Layout.minimumWidth: 40
    Layout.preferredHeight: 24
    Text {
      anchors.fill: parent
      horizontalAlignment: Text.AlignRight
      verticalAlignment: Text.AlignVCenter
      text: bar.pathText
      color: Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideMiddle
    }
  }
}
