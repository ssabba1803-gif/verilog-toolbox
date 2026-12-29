import QtQuick
import QtQuick.Layouts

// 상단 한 줄: APB Reg Gen · *.xlsx → APB4 RTL · 아이콘 5종 · 최근 파일 ·
// 모듈명 입력. (Port Ext / Top Gen 헤더 패밀리룩)
RowLayout {
  id: bar
  property string moduleName: ""
  property string moduleError: ""
  property var recentFiles: []
  property bool validateEnabled: true
  property bool generateEnabled: true
  signal moduleEdited(string value)
  signal templateRequested()
  signal openRequested()
  signal validateRequested()
  signal generateRequested()
  signal compareRequested()
  signal recentChosen(string path)

  z: 50
  spacing: 6

  Text {
    text: "APB Reg Gen"
    color: Theme.textMain
    font.pixelSize: 18
    font.bold: true
  }
  Text {
    text: "*.xlsx → APB4 RTL"
    color: Theme.textDim
    font.pixelSize: 11
    Layout.alignment: Qt.AlignBottom
    Layout.bottomMargin: 2
    Layout.rightMargin: 4
  }
  HeaderIconButton {
    objectName: "apbTemplateButton"
    iconSource: "icons/excel_template.svg"
    tip: "2시트 Excel 템플릿 다운로드"
    onClicked: bar.templateRequested()
  }
  HeaderIconButton {
    objectName: "apbOpenButton"
    iconSource: "icons/excel_open.svg"
    tip: "Excel 열기 (.xlsx 주소 맵)"
    onClicked: bar.openRequested()
  }
  HeaderIconButton {
    objectName: "apbValidateButton"
    iconSource: "icons/refresh.svg"
    tip: "Excel 내용 검증"
    enabled: bar.validateEnabled === true
    onClicked: bar.validateRequested()
  }
  HeaderIconButton {
    objectName: "apbGenerateButton"
    iconSource: "icons/play_accent.svg"
    tip: "APB4 Verilog-2001 RTL 생성"
    enabled: bar.generateEnabled === true
    onClicked: bar.generateRequested()
  }
  HeaderIconButton {
    objectName: "apbCompareButton"
    iconSource: "icons/compare.svg"
    tip: "두 Excel 맵 비교"
    onClicked: bar.compareRequested()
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
  Item { Layout.fillWidth: true; Layout.minimumWidth: 24 }
  ModuleField {
    Layout.preferredWidth: 190
    Layout.minimumWidth: 110
    Layout.alignment: Qt.AlignVCenter
    text: bar.moduleName
    errorText: bar.moduleError
    onEdited: function (value) { bar.moduleEdited(value) }
  }
}
