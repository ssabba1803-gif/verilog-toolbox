import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
  id: page
  property var ui: apbReg.ui
  Backdrop { anchors.fill: parent }
  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 20
    spacing: 12
    TopBar {
      Layout.fillWidth: true
      Layout.rightMargin: 140
      moduleName: page.ui.moduleName || ""
      moduleError: page.ui.moduleError || ""
      recentFiles: page.ui.recentFiles || []
      onModuleEdited: function (value) { apbReg.setModuleName(value) }
      onTemplateRequested: dialogs.openTemplate()
      onCompareRequested: apbDiffer.openDiff()
      onRecentChosen: function (path) { apbReg.openRecent(path) }
    }
    FileBar {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      fileName: page.ui.fileName || ""
      statusText: page.ui.statusText || ""
      validationOk: page.ui.validationOk === true
      onOpenRequested: dialogs.openExcel()
      onValidateRequested: apbReg.runValidation()
      onGenerateRequested: apbReg.generateRtl()
    }
    AutoReloadBar {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      autoReload: page.ui.autoReload === true
      reloadNote: page.ui.reloadNote || ""
      onToggled: function (v) { apbReg.setAutoReload(v) }
    }
    SimBar {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      simEnabled: page.ui.simEnabled === true
      simRunning: page.ui.simRunning === true
      onSimToggled: function (v) { apbReg.setSimEnabled(v) }
      onRunRequested: {
        if (page.ui.simRunning === true) { apbReg.cancelSimCheck() }
        else { apbReg.runSimCheck() }
      }
    }
    EmptyState {
      visible: page.ui.hasFile !== true
      Layout.fillWidth: true
      Layout.fillHeight: true
      statusText: page.ui.statusText || ""
      errorText: page.ui.errorText || ""
      onFileChosen: function (path) { apbReg.openFile(path) }
      onOpenRequested: dialogs.openExcel()
      onTemplateRequested: dialogs.openTemplate()
    }
    Workspace {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      Layout.fillHeight: true
      codeText: page.ui.codeText || ""
      codeReady: page.ui.codeReady === true
      onSaveRequested: dialogs.openVerilog()
      onHeaderRequested: dialogs.openHeader()
      onSpecRequested: dialogs.openSpec()
    }
    StatusBadge {
      visible: page.ui.hasFile === true
               && (page.ui.errorText || "").length > 0
      kind: "error"; label: page.ui.errorText || ""
      Layout.fillWidth: true
    }
  }
  AppDialogs { id: dialogs }
  PageOverlays { anchors.fill: parent }
  DropArea {
    anchors.fill: parent
    onDropped: function (drop) {
      if (drop.hasUrls && drop.urls.length > 0) {
        apbReg.openFile(drop.urls[0])
      }
    }
  }
}
