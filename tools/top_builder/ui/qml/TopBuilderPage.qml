import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
  id: page
  property var ui: topBuilder.ui

  Backdrop { anchors.fill: parent }

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 22
    spacing: 14

    TopHeader {
      Layout.fillWidth: true
      topName: page.ui.topName || ""
      topNameError: page.ui.topNameError || ""
      onTopNameEdited: function (value) { topBuilder.setTopName(value) }
      onFolderRequested: dialogs.openFolder()
    }

    FolderBar {
      visible: page.ui.hasFolder === true
      Layout.fillWidth: true
      folderName: page.ui.folderName || ""
      statusText: page.ui.statusText || ""
      errorText: page.ui.errorText || ""
      onFolderRequested: dialogs.openFolder()
      onRebuildRequested: topBuilder.rebuild()
      onAutoMatchRequested: topBuilder.autoMatch()
    }

    WarningPanel {
      visible: page.ui.hasFolder === true
      Layout.fillWidth: true
      warningCount: page.ui.warningCount || 0
      warnings: page.ui.warnings || []
      notes: page.ui.autoNotes || []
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

  DropArea {
    anchors.fill: parent
    onDropped: function (drop) {
      if (drop.hasUrls && drop.urls.length > 0) {
        topBuilder.openFolder(drop.urls[0])
      }
    }
  }
}
