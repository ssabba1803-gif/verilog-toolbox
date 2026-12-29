import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
  id: page
  property var ui: topBuilder.ui
  Backdrop { anchors.fill: parent }
  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 20
    spacing: 12
    TopHeader {
      Layout.fillWidth: true
      Layout.rightMargin: 140
      topName: page.ui.topName || ""
      topNameError: page.ui.topNameError || ""
      recentFiles: page.ui.recentFiles || []
      onTopNameEdited: function (value) { topBuilder.setTopName(value) }
      onFolderRequested: dialogs.openFolder()
      onRecentChosen: function (path) { topBuilder.openRecent(path) }
    }
    FolderBar {
      visible: page.ui.hasFolder === true
      Layout.fillWidth: true
      folderName: page.ui.folderName || ""
      statusText: page.ui.statusText || ""
      errorText: page.ui.errorText || ""
      onFolderRequested: dialogs.openFolder()
      onRebuildRequested: topBuilder.rebuild()
    }
    AutoReloadBar {
      visible: page.ui.hasFolder === true
      Layout.fillWidth: true
      autoReload: page.ui.autoReload === true
      reloadNote: page.ui.reloadNote || ""
      onToggled: function (v) { topBuilder.setAutoReload(v) }
    }
    WarningPanel {
      Layout.fillWidth: true
      warningCount: page.ui.warningCount || 0
      warnings: page.ui.warnings || []
    }
    EmptyState {
      visible: page.ui.hasFolder !== true
      Layout.fillWidth: true; Layout.fillHeight: true
      statusText: page.ui.statusText || ""
      errorText: page.ui.errorText || ""
      onFolderChosen: function (path) { topBuilder.openFolder(path) }
      onFolderRequested: dialogs.openFolder()
    }
    Workspace {
      visible: page.ui.hasFolder === true
      Layout.fillWidth: true
      Layout.fillHeight: true
      codeText: page.ui.codeText || ""
      codeReady: page.ui.codeReady === true
      onSaveRequested: dialogs.saveVerilog()
      onSvgRequested: dialogs.saveSvg()
      onStubRequested: dialogs.saveStubs()
      onConstraintRequested: dialogs.saveConstraints()
      onEditSaveRequested: editSaveDialog.opened = true
      onVerifyReportRequested: dialogs.saveVerifyReport()
    }
    StatusBadge {
      visible: page.ui.hasFolder === true
               && (page.ui.errorText || "").length > 0
      kind: "error"; label: page.ui.errorText || ""
      Layout.fillWidth: true
    }
  }
  AppDialogs { id: dialogs }
  ErrorDialog {
    anchors.fill: parent; visible: page.ui.errorDialogOpen === true
    onClosed: topBuilder.closeErrors()
  }
  EditSaveDialog {
    id: editSaveDialog; anchors.fill: parent
    onSaveAsRequested: dialogs.saveEditsAs()
    onClosed: editSaveDialog.opened = false
  }
  DropArea {
    anchors.fill: parent
    onDropped: function (drop) {
      if (drop.hasUrls && drop.urls.length > 0) {
        topBuilder.openFolder(drop.urls[0])
      }
    }
  }
}
