import QtQuick
import QtQuick.Layouts

// 상단 한 줄: Top Gen · *.xlsx → Top Verilog · 핵심 액션 아이콘 ·
// Top 모듈명 · 최근 파일. (Port Ext 헤더 패밀리룩)
RowLayout {
  id: bar
  property var ui: topBuilder.ui
  signal folderRequested()
  signal externalRequested()
  signal l2TbRequested()
  signal saveRequested()
  signal svgRequested()
  signal stubRequested()
  signal constraintRequested()
  signal editSaveRequested()

  z: 50
  spacing: 4

  Text {
    text: "Top Gen"
    color: Theme.textMain
    font.pixelSize: 18
    font.bold: true
  }
  Text {
    visible: bar.width > 760
    text: "*.xlsx → Top Verilog"
    color: Theme.textDim
    font.pixelSize: 11
    Layout.alignment: Qt.AlignBottom
    Layout.bottomMargin: 2
    Layout.rightMargin: 2
  }
  HeaderIconButton {
    objectName: "topOpenButton"
    iconSource: "icons/folder_open.svg"
    tip: "폴더 열기 (입력 su*.xlsx)"
    onClicked: bar.folderRequested()
  }
  HeaderIconButton {
    objectName: "topRebuildButton"
    iconSource: "icons/refresh.svg"
    tip: "다시 조립"
    enabled: bar.ui.hasFolder === true
    onClicked: topBuilder.rebuild()
  }
  HeaderIconButton {
    iconSource: "icons/check.svg"
    tip: "L1 검증만 다시"
    enabled: bar.ui.verifyAvailable === true
    onClicked: topBuilder.verifyNow()
  }
  HeaderIconButton {
    objectName: "topExternalButton"
    iconSource: "icons/external.svg"
    tip: "외부 top.v 검증"
    enabled: bar.ui.hasFolder === true
    onClicked: bar.externalRequested()
  }
  HeaderIconButton {
    objectName: "topL2TbButton"
    iconSource: "icons/file_plus.svg"
    tip: "L2 TB 생성"
    enabled: bar.ui.hasFolder === true
    onClicked: bar.l2TbRequested()
  }
  Rectangle {
    width: 1
    height: 16
    color: Theme.borderMid
    Layout.leftMargin: 2
    Layout.rightMargin: 2
  }
  HeaderIconButton {
    objectName: "topSaveButton"
    iconSource: "icons/save_white.svg"
    tip: "Top Verilog .v 저장"
    enabled: bar.ui.codeReady === true
    onClicked: bar.saveRequested()
  }
  HeaderIconButton {
    iconSource: "icons/image.svg"
    tip: "블록도 .svg 저장"
    enabled: bar.ui.codeReady === true
    onClicked: bar.svgRequested()
  }
  HeaderIconButton {
    iconSource: "icons/file.svg"
    tip: "스텁 .v 저장"
    enabled: bar.ui.hasFolder === true
    onClicked: bar.stubRequested()
  }
  HeaderIconButton {
    iconSource: "icons/doc.svg"
    tip: "제약 초안 저장 (.sdc/.xdc)"
    enabled: bar.ui.codeReady === true
    onClicked: bar.constraintRequested()
  }
  HeaderIconButton {
    visible: (bar.ui.editCount || 0) > 0
    iconSource: "icons/excel_white.svg"
    tip: "수정 Excel 저장 (" + (bar.ui.editCount || 0) + ")"
    onClicked: bar.editSaveRequested()
  }
  HeaderIconButton {
    visible: (bar.ui.editCount || 0) > 0
    iconSource: "icons/undo.svg"
    tip: "편집 되돌리기"
    onClicked: topBuilder.discardEdits()
  }
  Item { Layout.fillWidth: true; Layout.minimumWidth: 8 }
  ModuleField {
    Layout.preferredWidth: 190
    Layout.minimumWidth: 110
    Layout.alignment: Qt.AlignVCenter
    text: bar.ui.topName || ""
    errorText: bar.ui.topNameError || ""
    onEdited: function (value) { topBuilder.setTopName(value) }
  }
  RecentMenu {
    entries: bar.ui.recentFiles || []
    onChosen: function (path) { topBuilder.openRecent(path) }
  }
}
