import QtQuick

Item {
  ErrorDialog {
    anchors.fill: parent
    visible: apbReg.ui.errorDialogOpen === true
    onClosed: apbReg.closeErrors()
  }
  SimResultDialog {
    anchors.fill: parent
    visible: apbReg.ui.simDialogOpen === true
    ui: apbReg.ui
    onClosed: apbReg.closeSimDialog()
  }
  MapDiffDialog {
    anchors.fill: parent
    visible: apbDiffer.ui.diffOpen === true
    onClosed: apbDiffer.closeDiff()
  }
}
