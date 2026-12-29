import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 상단 한 줄: 제목 · *.xlsx → *.v / *.vh · 아이콘 4종 · 축약 저장 경로.
RowLayout {
  id: bar
  property var ui: ({})
  signal templateRequested()
  signal openRequested()
  signal generateRequested()
  signal refreshRequested()
  signal savePathClicked()

  z: 50
  spacing: 6

  Text {
    text: "APB Demux Gen"
    color: Theme.textMain
    font.pixelSize: 18
    font.bold: true
  }
  Text {
    text: "*.xlsx → *.v / *.vh"
    color: Theme.textDim
    font.pixelSize: 11
    Layout.alignment: Qt.AlignBottom
    Layout.bottomMargin: 2
    Layout.rightMargin: 4
  }
  HeaderIconButton {
    objectName: "dmxTemplateButton"
    iconSource: "icons/excel_template.svg"
    tip: "Excel 템플릿 다운로드 (샘플 SubTop A1A~A2B2 예시 포함)"
    onClicked: bar.templateRequested()
  }
  HeaderIconButton {
    objectName: "dmxOpenButton"
    iconSource: "icons/excel_open.svg"
    tip: "Excel 열기 (.xlsx 주소 맵)"
    onClicked: bar.openRequested()
  }
  HeaderIconButton {
    objectName: "dmxGenerateButton"
    iconSource: "icons/play_accent.svg"
    tip: "생성 / 저장 (apb_demux_<SubTop>.v + apb_demux_top.v + "
         + "global_define.vh)"
    enabled: bar.ui.ok === true
    onClicked: bar.generateRequested()
  }
  HeaderIconButton {
    objectName: "dmxRefreshButton"
    iconSource: "icons/refresh.svg"
    tip: "새로고침 (Excel 다시 읽기 · 자동 재로드 없음)"
    enabled: bar.ui.hasFile === true
    onClicked: bar.refreshRequested()
  }
  Rectangle {
    width: 1
    height: 18
    color: Theme.borderMid
    Layout.leftMargin: 2
    Layout.rightMargin: 2
  }
  Item {
    Layout.fillWidth: true
    Layout.minimumWidth: 110
    Layout.preferredHeight: 24
    Text {
      anchors.fill: parent
      horizontalAlignment: Text.AlignRight
      verticalAlignment: Text.AlignVCenter
      text: {
        var p = bar.ui.savePath || ""
        var n = bar.ui.moduleCount || 0
        if (bar.ui.hasFile === true && bar.ui.ok === true) {
          return "저장: " + p + " (" + n + "개 SubTop · global_define"
              + ".vh · apb_demux_top.v)"
        }
        return "저장: " + p
      }
      color: Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideMiddle
    }
    MouseArea {
      id: pathArea
      anchors.fill: parent
      hoverEnabled: true
      cursorShape: Qt.PointingHandCursor
      onClicked: bar.savePathClicked()
    }
    ToolTip.visible: pathArea.containsMouse
    ToolTip.delay: 400
    ToolTip.text: "저장 폴더: " + (bar.ui.savePathFull || "")
                  + "\n클릭해서 저장 폴더 변경"
  }
}
