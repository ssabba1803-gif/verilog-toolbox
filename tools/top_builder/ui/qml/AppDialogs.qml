import QtQuick
import QtQuick.Dialogs

Item {
  id: dialogs
  function openFolder() { folderDialog.open() }
  function saveVerilog() {
    var url = topBuilder.ui.suggestedSaveUrl || ""
    if (url.length > 0) {
      saveDialog.currentFile = url
    }
    saveDialog.open()
  }

  FolderDialog {
    id: folderDialog
    title: "su<숫자>_<모듈명>.xlsx 폴더 선택"
    onAccepted: topBuilder.openFolder(selectedFolder)
  }
  FileDialog {
    id: saveDialog
    title: "Top Verilog 파일 저장"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "v"
    nameFilters: ["Verilog (*.v)"]
    onAccepted: topBuilder.saveVerilog(selectedFile)
  }
}
