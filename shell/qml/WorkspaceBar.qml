import QtQuick
import QtQuick.Dialogs

Column {
  id: bar
  spacing: 8

  Row {
    spacing: 8
    WorkspaceButton {
      text: "작업 저장"
      onClicked: saveDialog.open()
    }
    WorkspaceButton {
      text: "작업 불러오기"
      highlight: true
      onClicked: openDialog.open()
    }
  }
  Text {
    width: bar.width
    visible: (workspace.ui.workspaceStatus || "").length > 0
    text: workspace.ui.workspaceStatus || ""
    color: workspace.ui.workspaceError === true ? Theme.danger
                                                : Theme.textDim
    font.pixelSize: 11
    wrapMode: Text.Wrap
  }
  Text {
    text: "v" + toolboxMeta.version + " · 오프라인 · Qt 6"
    color: Theme.textDim
    font.pixelSize: 11
  }

  FileDialog {
    id: saveDialog
    title: "작업 상태 저장 (.json)"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "json"
    nameFilters: ["Workspace JSON (*.json)"]
    onAccepted: workspace.saveWorkspace(selectedFile)
  }
  FileDialog {
    id: openDialog
    title: "작업 상태 불러오기 (.json)"
    nameFilters: ["Workspace JSON (*.json)"]
    onAccepted: workspace.loadWorkspace(selectedFile)
  }
}
