import QtQuick
import QtQuick.Layouts

// 결과 화면: 왼쪽 = 검증 요약 + 연결된 모듈,
// 오른쪽 = 연결도 / Verilog / 저장 전 확인 / 연결 검증 / 모듈·연결.
RowLayout {
  id: space
  property string codeText: ""
  property bool codeReady: false
  property int view: 0
  signal saveRequested()
  signal svgRequested()
  signal stubRequested()
  signal constraintRequested()
  signal editSaveRequested()
  signal verifyReportRequested()

  spacing: 6

  ColumnLayout {
    Layout.preferredWidth: 268
    Layout.minimumWidth: 220
    Layout.maximumWidth: 320
    Layout.fillHeight: true
    spacing: 5
    VerifySummaryBar {
      Layout.fillWidth: true
      onDetailRequested: space.view = 3
    }
    ConnectedModulesPanel {
      Layout.fillWidth: true
      Layout.fillHeight: true
    }
  }

  ColumnLayout {
    Layout.fillWidth: true
    Layout.fillHeight: true
    spacing: 5

    RowLayout {
      Layout.fillWidth: true
      spacing: 5
      PillButton {
        text: "연결도"
        primary: space.view === 0
        implicitHeight: 26
        tip: "de / APB(PSEL) 연결도 미리보기"
        onClicked: space.view = 0
      }
      PillButton {
        text: "Verilog"
        primary: space.view === 1
        implicitHeight: 26
        tip: "Top Verilog 미리보기"
        onClicked: space.view = 1
      }
      PillButton {
        text: "저장 전 확인"
        primary: space.view === 2
        implicitHeight: 26
        tip: "저장 전 차단 오류·요약"
        onClicked: space.view = 2
      }
      PillButton {
        text: "연결 검증"
        primary: space.view === 3
        implicitHeight: 26
        tip: "L1 정적 왕복 검증 상세"
        onClicked: space.view = 3
      }
      PillButton {
        text: "모듈 · 연결"
        primary: space.view === 4
        implicitHeight: 26
        tip: "모듈·인스턴스 편집 · 연결 점검"
        onClicked: space.view = 4
      }
      Item { Layout.fillWidth: true }
    }

    Item {
      Layout.fillWidth: true
      Layout.fillHeight: true
      DiagramPanel {
        visible: space.view === 0
        anchors.fill: parent
        onPptCopyRequested: topBuilder.copyDiagramSvg()
      }
      GlassPanel {
        visible: space.view === 1; anchors.fill: parent
        ColumnLayout {
          anchors.fill: parent; anchors.margins: 8; spacing: 6
          VerilogPreviewTab {
            Layout.fillWidth: true
            Layout.fillHeight: true
            codeText: space.codeText
            codeReady: space.codeReady
            onSaveRequested: space.saveRequested()
            onSvgRequested: space.svgRequested()
            onStubRequested: space.stubRequested()
            onConstraintRequested: space.constraintRequested()
          }
        }
      }
      GlassPanel {
        visible: space.view === 2; anchors.fill: parent
        ColumnLayout {
          anchors.fill: parent; anchors.margins: 10
          PreviewSummary {
            Layout.fillWidth: true
            Layout.fillHeight: true
            onEditSaveRequested: space.editSaveRequested()
          }
        }
      }
      GlassPanel {
        visible: space.view === 3; anchors.fill: parent
        ColumnLayout {
          anchors.fill: parent; anchors.margins: 8
          VerifyPanel {
            Layout.fillWidth: true
            Layout.fillHeight: true
            onReportRequested: space.verifyReportRequested()
          }
        }
      }
      RowLayout {
        visible: space.view === 4; anchors.fill: parent
        spacing: 8
        FileList {
          Layout.fillWidth: true; Layout.preferredWidth: 560
          Layout.fillHeight: true
        }
        ConnectionPanel {
          Layout.fillWidth: true; Layout.preferredWidth: 460
          Layout.fillHeight: true
          onSaveRequested: space.editSaveRequested()
        }
      }
    }
  }
}
