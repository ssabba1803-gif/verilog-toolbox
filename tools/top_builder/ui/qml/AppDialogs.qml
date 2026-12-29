import QtQuick
import QtQuick.Dialogs
Item {
  id: dialogs
  function openFolder() { folderDialog.open() }
  function openExternalVerify() { externalDialog.open() }
  function saveL2Tb() { tbDialog.open() }
  function saveVerilog() {
    var url = topBuilder.ui.suggestedSaveUrl || ""
    if (url.length > 0) { saveDialog.currentFile = url }
    saveDialog.open()
  }
  function saveSvg() {
    var url = topBuilder.ui.suggestedSvgUrl || ""
    if (url.length > 0) { svgDialog.currentFile = url }
    svgDialog.open()
  }
  function saveStubs() { stubDialog.open() }
  function saveConstraints() {
    var url = topBuilder.ui.suggestedConstraintUrl || ""
    if (url.length > 0) { constraintDialog.currentFile = url }
    constraintDialog.open()
  }
  function saveVerifyReport() {
    var url = topBuilder.ui.suggestedVerifyUrl || ""
    if (url.length > 0) { verifyDialog.currentFile = url }
    verifyDialog.open()
  }
  function saveEditsAs() {
    if ((topBuilder.ui.editedFileCount || 0) > 1) {
      saveEditsFolder.open()
      return
    }
    var url = topBuilder.ui.editSaveSuggestedUrl || ""
    if (url.length > 0) { saveEditsFile.currentFile = url }
    saveEditsFile.open()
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
  FileDialog {
    id: svgDialog
    title: "연결 블록도 SVG 저장"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "svg"
    nameFilters: ["SVG (*.svg)"]
    onAccepted: topBuilder.saveBlockDiagram(selectedFile)
  }
  FolderDialog {
    id: stubDialog
    title: "서브모듈 스텁 .v 저장 폴더 선택"
    onAccepted: topBuilder.saveStubs(selectedFolder)
  }
  FileDialog {
    id: constraintDialog
    title: "제약 초안 저장 (SDC / XDC)"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "sdc"
    nameFilters: ["SDC (*.sdc)", "XDC (*.xdc)", "Tcl (*.tcl)"]
    onAccepted: topBuilder.saveConstraints(selectedFile)
  }
  FileDialog {
    id: saveEditsFile
    title: "수정 Excel 다른 이름으로 저장"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "xlsx"
    nameFilters: ["Excel (*.xlsx)"]
    onAccepted: topBuilder.saveEditedExcelAs(selectedFile)
  }
  FileDialog {
    id: verifyDialog
    title: "L1 검증 보고서 저장"
    fileMode: FileDialog.SaveFile; defaultSuffix: "txt"
    nameFilters: ["Text (*.txt)", "CSV (*.csv)"]
    onAccepted: topBuilder.saveVerifyReport(selectedFile)
  }
  FolderDialog {
    id: saveEditsFolder
    title: "수정 Excel을 저장할 폴더 선택 (파일 이름 유지)"
    onAccepted: topBuilder.saveEditedExcelAs(selectedFolder)
  }
  FileDialog {
    id: externalDialog
    title: "검증할 외부 top.v 선택"
    fileMode: FileDialog.OpenFile
    nameFilters: ["Verilog (*.v)"]
    onAccepted: topBuilder.verifyExternalFile(selectedFile)
  }
  FileDialog {
    id: tbDialog
    title: "L2 연결 TB 저장"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "v"
    nameFilters: ["Verilog (*.v)"]
    onAccepted: topBuilder.emitL2Tb(selectedFile)
  }
}
