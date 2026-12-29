import QtQuick
import QtQuick.Layouts

// 미리보기 패널: [Verilog 미리보기] / [저장 전 확인] 탭.
GlassPanel {
  id: view
  property string codeText: ""
  property bool codeReady: false
  property int tab: 0
  signal saveRequested()
  signal svgRequested()
  signal stubRequested()
  signal constraintRequested()
  signal editSaveRequested()
  signal verifyReportRequested()
  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 14
    spacing: 8
    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      PillButton {
        text: "Verilog 미리보기"
        primary: view.tab === 0
        implicitHeight: 30
        onClicked: view.tab = 0
      }
      PillButton {
        text: "저장 전 확인"
        primary: view.tab === 1
        implicitHeight: 30
        onClicked: view.tab = 1
      }
      PillButton {
        text: "연결 검증" + (topBuilder.ui.verifyBadgeShort
              ? " · " + topBuilder.ui.verifyBadgeShort : "")
        primary: view.tab === 2
        implicitHeight: 30
        onClicked: view.tab = 2
      }
      Item { Layout.fillWidth: true }
      Text {
        text: "파일 저장 전 미리보기"
        color: Theme.textDim
        font.pixelSize: 11
      }
    }
    VerilogPreviewTab {
      visible: view.tab === 0
      Layout.fillWidth: true
      Layout.fillHeight: true
      codeText: view.codeText
      codeReady: view.codeReady
      onSaveRequested: view.saveRequested()
      onSvgRequested: view.svgRequested()
      onStubRequested: view.stubRequested()
      onConstraintRequested: view.constraintRequested()
    }
    PreviewSummary {
      visible: view.tab === 1
      Layout.fillWidth: true
      Layout.fillHeight: true
      onEditSaveRequested: view.editSaveRequested()
    }
    VerifyPanel {
      visible: view.tab === 2
      Layout.fillWidth: true
      Layout.fillHeight: true
      onReportRequested: view.verifyReportRequested()
    }
  }
}
