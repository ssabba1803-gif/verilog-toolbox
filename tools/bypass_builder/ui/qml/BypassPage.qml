import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
  id: page
  property var ui: bypassBuilder.ui
  Backdrop { anchors.fill: parent }
  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 20
    spacing: 10
    BypassHeader {
      Layout.fillWidth: true
      recentFiles: page.ui.recentFiles || []
      onOpenVerilogRequested: dialogs.openVerilog()
      onOpenExcelRequested: dialogs.openExcel()
      onTemplateRequested: dialogs.openTemplate()
      onRecentChosen: function (path) { bypassBuilder.openRecent(path) }
    }
    BypassStepStrip {
      Layout.fillWidth: true
      hasFile: page.ui.hasFile === true
      codeReady: page.ui.codeReady === true
    }
    BypassFileBar {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      fileName: page.ui.fileName || ""
      moduleName: page.ui.moduleName || ""
      outputName: page.ui.outputName || ""
      statusText: page.ui.statusText || ""
    }
    AutoReloadBar {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      autoReload: page.ui.autoReload === true
      reloadNote: page.ui.reloadNote || ""
      onToggled: function (v) { bypassBuilder.setAutoReload(v) }
    }
    Text {
      visible: page.ui.hasFile === true
               && (page.ui.errorText || "").length > 0
      text: page.ui.hasFile === true ? (page.ui.errorText || "") : ""
      color: Theme.danger
      font.pixelSize: 12
      wrapMode: Text.WordWrap
      Layout.fillWidth: true
    }
    BypassEmptyCard {
      visible: page.ui.hasFile !== true
      Layout.fillWidth: true
      Layout.fillHeight: true
      statusText: page.ui.statusText || ""
      errorText: page.ui.errorText || ""
      onOpenVerilogRequested: dialogs.openVerilog()
      onOpenExcelRequested: dialogs.openExcel()
      onTemplateRequested: dialogs.openTemplate()
    }
    BypassRulePanel {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      ui: page.ui
      rules: page.ui.rules || []
    }
    BypassPreview {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      Layout.fillHeight: true
      codeText: page.ui.codeText || ""
      codeReady: page.ui.codeReady === true
      outputName: page.ui.outputName || ""
      onSaveRequested: dialogs.openSave()
    }
  }
  BypassAppDialogs { id: dialogs }
  DropArea {
    anchors.fill: parent
    onDropped: function (drop) {
      if (drop.hasUrls && drop.urls.length > 0) {
        bypassBuilder.openFile(drop.urls[0])
      }
    }
  }
}
