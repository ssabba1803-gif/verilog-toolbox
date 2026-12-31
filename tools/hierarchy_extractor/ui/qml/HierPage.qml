import QtQuick
import QtQuick.Layouts

Item {
  id: page
  property var ui: hierExtractor.ui
  property var load: hierExtractor.load
  // 셸(ToolHost)이 받아 다른 도구 화면으로 전환한다(예: signal_tracer).
  signal navigateRequested(string toolId)
  // --popup 단일 도구 창에서는 다른 화면으로 나가는 버튼을 숨긴다.
  readonly property bool inPopup: (typeof popupMode !== "undefined")
                                  && popupMode === true
  Backdrop { anchors.fill: parent }
  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 10
    spacing: 6
    HierHeader {
      Layout.fillWidth: true
      Layout.rightMargin: 140
      pathText: page.ui.inputPath || ""
      showEntry: !page.inPopup
      onFolderRequested: dialogs.openFolder()
      onSignalTracerRequested: page.navigateRequested("signal_tracer")
    }
    HierLoadPanel {
      Layout.fillWidth: true
      load: page.load
      onCancelRequested: hierExtractor.cancelLoad()
    }
    HierEmptyCard {
      visible: page.ui.hasInput !== true
      Layout.fillWidth: true
      Layout.fillHeight: true
      statusText: page.ui.statusText || ""
      errorText: page.ui.errorText || ""
      onFolderRequested: dialogs.openFolder()
    }
    HierSummaryBar {
      visible: page.ui.hasInput === true
      Layout.fillWidth: true
      ui: page.ui
    }
    HierOptionsBar {
      visible: page.ui.hasInput === true
      Layout.fillWidth: true
      ui: page.ui
      onApplyRequested: function (ex) { hierExtractor.applyOptions(ex) }
      onTopChosen: function (top) { hierExtractor.selectTop(top) }
    }
    Text {
      visible: page.ui.hasInput === true
               && (page.ui.errorText || "").length > 0
      text: page.ui.hasInput === true ? (page.ui.errorText || "") : ""
      color: Theme.danger
      font.pixelSize: 12
      wrapMode: Text.WordWrap
      Layout.fillWidth: true
    }
    HierPreview {
      visible: page.ui.hasResult === true
               && (page.ui.selectedTop || "").length > 0
      Layout.fillWidth: true
      Layout.fillHeight: true
      ui: page.ui
      onExcelRequested: dialogs.openExcel()
      onTreeRequested: dialogs.openTree()
      onSyntaxRequested: dialogs.openSyntax()
    }
  }
  // 추출·저장 완료 토스트(파일명·경로 포함), 실패는 빨간 테두리.
  HierToast {
    id: toast
    z: 85
    anchors.horizontalCenter: parent.horizontalCenter
    anchors.top: parent.top
    anchors.topMargin: 46
    text: page.ui.toastText || ""
    serial: page.ui.toastSerial || 0
    ok: page.ui.toastOk !== false
  }
  HierAppDialogs { id: dialogs }
  HierDropArea { anchors.fill: parent }
}
