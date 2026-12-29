import QtQuick
import QtQuick.Layouts

Item {
  id: page
  property var ui: hierExtractor.ui
  property var load: hierExtractor.load
  Backdrop { anchors.fill: parent }
  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 10
    spacing: 6
    HierHeader {
      Layout.fillWidth: true
      Layout.rightMargin: 140
      recentFiles: page.ui.recentFiles || []
      pathText: page.ui.inputPath || ""
      onFolderRequested: dialogs.openFolder()
      onFilelistRequested: dialogs.openFilelist()
      onFilesRequested: dialogs.openFiles()
      onRecentChosen: function (path) { hierExtractor.openRecent(path) }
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
  HierAppDialogs { id: dialogs }
  HierDropArea { anchors.fill: parent }
}
