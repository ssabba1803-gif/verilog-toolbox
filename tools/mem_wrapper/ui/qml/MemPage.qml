import QtQuick
import QtQuick.Layouts
Item {
  id: page
  property var ui: memWrapper.ui
  Backdrop { anchors.fill: parent }
  ColumnLayout {
    anchors.fill: parent; anchors.margins: 20
    spacing: 10
    MemHeader {
      Layout.fillWidth: true
      recentFiles: page.ui.recentFiles || []
      onOpenExcelRequested: dialogs.openExcel()
      onTemplateRequested: dialogs.openTemplate()
      onConvertRequested: dialogs.openConvert()
      onRecentChosen: function (path) { memWrapper.openRecent(path) }
    }
    MemStepStrip {
      Layout.fillWidth: true
      hasFile: page.ui.hasFile === true
      codeReady: page.ui.codeReady === true
    }
    MemFileBar {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      fileName: page.ui.fileName || ""
      moduleName: page.ui.moduleName || ""
      memoryType: page.ui.memoryType || ""
      depth: page.ui.depth || 0
      dataWidth: page.ui.width || 0
      statusText: page.ui.statusText || ""
    }
    AutoReloadBar {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      autoReload: page.ui.autoReload === true
      reloadNote: page.ui.reloadNote || ""
      onToggled: function (v) { memWrapper.setAutoReload(v) }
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
    MemEmptyCard {
      visible: page.ui.hasFile !== true
      Layout.fillWidth: true
      Layout.fillHeight: true
      statusText: page.ui.statusText || ""
      errorText: page.ui.errorText || ""
      onOpenExcelRequested: dialogs.openExcel()
      onTemplateRequested: dialogs.openTemplate()
      onConvertRequested: dialogs.openConvert()
    }
    MemSummaryCard {
      visible: page.ui.hasFile === true && page.ui.codeReady === true
      Layout.fillWidth: true; ui: page.ui; ports: page.ui.ports || []
    }
    MemPreview {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      Layout.fillHeight: true
      verilogText: page.ui.verilogText || ""
      tclText: page.ui.tclText || ""
      coeText: page.ui.coeText || ""
      hexText: page.ui.hexText || ""
      codeReady: page.ui.codeReady === true
      hasInit: page.ui.hasInit === true
      outputName: page.ui.outputName || ""
      tclName: page.ui.tclName || ""
      coeName: page.ui.coeName || ""
      hexName: page.ui.hexName || ""
      onSaveRequested: dialogs.openSaveAll()
    }
  }
  MemAppDialogs { id: dialogs }
  DropArea {
    anchors.fill: parent
    onDropped: function (drop) {
      if (drop.hasUrls && drop.urls.length > 0) {
        memWrapper.openFile(drop.urls[0])
      }
    }
  }
}