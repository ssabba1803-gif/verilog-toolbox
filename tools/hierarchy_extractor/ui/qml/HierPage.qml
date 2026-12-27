import QtQuick
import QtQuick.Layouts

Item {
  id: page
  property var ui: hierExtractor.ui
  Backdrop { anchors.fill: parent }
  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 18
    spacing: 8
    HierHeader {
      Layout.fillWidth: true
      recentFiles: page.ui.recentFiles || []
      onFolderRequested: dialogs.openFolder()
      onFilelistRequested: dialogs.openFilelist()
      onFilesRequested: dialogs.openFiles()
      onRecentChosen: function (path) { hierExtractor.openRecent(path) }
    }
    HierEmptyCard {
      visible: page.ui.hasInput !== true
      Layout.fillWidth: true
      Layout.fillHeight: true
      statusText: page.ui.statusText || ""
      errorText: page.ui.errorText || ""
      onFolderRequested: dialogs.openFolder()
      onFilelistRequested: dialogs.openFilelist()
      onFilesRequested: dialogs.openFiles()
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
      onApplyRequested: function (ex, defs) {
        hierExtractor.applyOptions(ex, defs)
      }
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
    HierDiagPanel {
      visible: page.ui.hasInput === true
               && (page.ui.diagItems || []).length > 0
      Layout.fillWidth: true
      items: page.ui.diagItems || []
    }
    HierPreview {
      visible: page.ui.hasResult === true
               && (page.ui.selectedTop || "").length > 0
      Layout.fillWidth: true
      Layout.fillHeight: true
      ui: page.ui
      onExcelRequested: dialogs.openExcel()
      onTreeRequested: dialogs.openTree()
      onFilelistRequested: dialogs.openF()
      onSyntaxRequested: dialogs.openSyntax()
    }
  }
  HierAppDialogs { id: dialogs }
  DropArea {
    anchors.fill: parent
    onDropped: function (drop) {
      if (!drop.hasUrls || drop.urls.length === 0) { return }
      if (drop.urls.length > 1) {
        hierExtractor.openFiles(drop.urls)
        return
      }
      var u = drop.urls[0].toString()
      if (u.toLowerCase().endsWith(".f")) {
        hierExtractor.openFilelist(u)
        return
      }
      hierExtractor.openFolder(u)
    }
  }
}
