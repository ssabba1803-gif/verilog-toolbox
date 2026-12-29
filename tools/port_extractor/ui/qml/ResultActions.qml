import QtQuick
import QtQuick.Layouts

RowLayout {
  id: actions
  property var ui: ({})
  property bool headerOn: true
  property int selectedCount: 0
  signal headerToggled(bool value)
  signal copyAll()
  signal copySelected()

  spacing: 10

  PillButton {
    text: "전체 복사"
    iconSource: "icons/copy.svg"
    tip: "모든 포트 행을 표로 복사"
    highlight: true
    onClicked: actions.copyAll()
  }
  PillButton {
    text: "선택 복사"
    iconSource: "icons/copy.svg"
    tip: "체크한 행만 복사"
    enabled: actions.selectedCount > 0
    onClicked: actions.copySelected()
  }
  ToggleSwitch {
    checked: actions.headerOn
    onToggled: function (v) { actions.headerToggled(v) }
  }
  Text {
    text: "머리글 포함"
    color: Theme.textBody
    font.pixelSize: 12
  }
  Item { Layout.fillWidth: true }
  PillButton {
    objectName: "excelExportButton"
    visible: actions.ui.canSave === true
    text: actions.ui.saved === true ? "Excel 다시 내보내기" : "Excel 내보내기"
    iconSource: "icons/excel_white.svg"
    tip: "포트 목록을 5열 Excel(.xlsx)로 저장"
    primary: true
    onClicked: portExtractor.saveNow()
  }
  PillButton {
    text: "Excel 열기"
    iconSource: "icons/external.svg"
    tip: "저장한 Excel 파일 열기"
    enabled: actions.ui.saved === true
    onClicked: portExtractor.openPath("excel")
  }
  PillButton {
    text: "폴더 열기"
    iconSource: "icons/folder_open.svg"
    tip: "저장 폴더 열기"
    onClicked: portExtractor.openPath("folder")
  }
  PillButton {
    text: "새 파일"
    iconSource: "icons/file_plus.svg"
    tip: "새 파일 선택 화면으로"
    onClicked: portExtractor.reset()
  }
}
