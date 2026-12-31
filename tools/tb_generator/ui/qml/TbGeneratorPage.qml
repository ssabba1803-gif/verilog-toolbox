import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
  id: page
  property var ui: tbController.ui
  Backdrop { anchors.fill: parent }
  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 10
    spacing: 6
    TbHeader {
      Layout.fillWidth: true
      Layout.rightMargin: 140
      recentFiles: page.ui.recentFiles || []
      pathText: page.ui.inputPath || ""
      onOpenVerilogRequested: dialogs.openVerilog()
      onOpenExcelRequested: dialogs.openExcel()
      onRecentChosen: function (path) { tbController.openRecent(path) }
    }
    StepStrip {
      Layout.fillWidth: true
      hasFile: page.ui.hasFile === true
      codeReady: page.ui.codeReady === true
    }
    TbFileBar {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      fileName: page.ui.fileName || ""
      statusText: page.ui.statusText || ""
    }
    AutoReloadBar {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      autoReload: page.ui.autoReload === true
      reloadNote: page.ui.reloadNote || ""
      onToggled: function (v) { tbController.setAutoReload(v) }
    }
    ClockResetPanel {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      ui: page.ui
      onClockEdited: function (v) { tbController.setClockName(v) }
      onResetEdited: function (v) { tbController.setResetName(v) }
      onPolarityToggled: function (v) { tbController.setResetActiveLow(v) }
    }
    Text {
      visible: (page.ui.errorText || "").length > 0
      text: page.ui.errorText || ""
      color: Theme.danger
      font.pixelSize: 12
      wrapMode: Text.WordWrap
      Layout.fillWidth: true
    }
    TbEmptyCard {
      visible: page.ui.hasFile !== true
      Layout.fillWidth: true
      Layout.fillHeight: true
      statusText: page.ui.statusText || ""
      errorText: page.ui.errorText || ""
      onOpenVerilogRequested: dialogs.openVerilog()
      onOpenExcelRequested: dialogs.openExcel()
    }
    TbPreview {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      Layout.fillHeight: true
      codeText: page.ui.codeText || ""
      codeReady: page.ui.codeReady === true
      moduleName: page.ui.moduleName || ""
      onSaveRequested: dialogs.openSave()
    }
  }
  // 실행·저장 완료 토스트(파일명·경로 포함), 실패는 빨간 테두리.
  TbToast {
    id: toast
    z: 85
    anchors.horizontalCenter: parent.horizontalCenter
    anchors.top: parent.top
    anchors.topMargin: 46
    text: page.ui.toastText || ""
    serial: page.ui.toastSerial || 0
    ok: page.ui.toastOk !== false
  }
  TbAppDialogs { id: dialogs }
  DropArea {
    anchors.fill: parent
    onDropped: function (drop) {
      if (drop.hasUrls && drop.urls.length > 0) {
        tbController.openFile(drop.urls[0])
      }
    }
  }
}
