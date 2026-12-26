import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
  id: page
  property var ui: apbReg.ui

  Backdrop { anchors.fill: parent }

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 22
    spacing: 14

    TopBar {
      Layout.fillWidth: true
      moduleName: page.ui.moduleName || ""
      moduleError: page.ui.moduleError || ""
      onModuleEdited: function (value) { apbReg.setModuleName(value) }
      onTemplateRequested: dialogs.openTemplate()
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
    }

    StatusBadge {
      visible: page.ui.hasFile === true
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
    onClosed: apbReg.closeErrors()
  }

  DropArea {
    anchors.fill: parent
    onDropped: function (drop) {
      if (drop.hasUrls && drop.urls.length > 0) {
        apbReg.openFile(drop.urls[0])
      }
    }
  }
}
