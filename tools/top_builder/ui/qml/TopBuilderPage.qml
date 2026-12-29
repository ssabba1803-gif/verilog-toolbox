import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
  id: page
  property var ui: topBuilder.ui

  Backdrop { anchors.fill: parent }

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 10
    spacing: 6

    TopHeader {
      Layout.fillWidth: true
      Layout.rightMargin: 140
      onFolderRequested: dialogs.openFolder()
      onExternalRequested: dialogs.openExternalVerify()
      onL2TbRequested: dialogs.saveL2Tb()
      onSaveRequested: dialogs.saveVerilog()
      onSvgRequested: dialogs.saveSvg()
      onStubRequested: dialogs.saveStubs()
      onConstraintRequested: dialogs.saveConstraints()
      onEditSaveRequested: editSaveDialog.opened = true
    }
    FolderBar {
      Layout.fillWidth: true
      visible: page.ui.hasFolder === true
      ui: page.ui
    }
    WarningPanel {
      Layout.fillWidth: true
      warningCount: page.ui.warningCount || 0
      warnings: page.ui.warnings || []
    }
    EmptyState {
      visible: page.ui.hasFolder !== true
      Layout.fillWidth: true
      Layout.fillHeight: true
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
      kind: "error"
      label: page.ui.errorText || ""
      Layout.fillWidth: true
    }
  }
  AppDialogs { id: dialogs }
  ErrorDialog {
    anchors.fill: parent
    visible: page.ui.errorDialogOpen === true
    onClosed: topBuilder.closeErrors()
  }
  EditSaveDialog {
    id: editSaveDialog
    anchors.fill: parent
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
