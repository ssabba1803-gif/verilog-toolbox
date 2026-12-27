import QtQuick
import QtQuick.Dialogs

// Hierarchy Extractor 파일 선택/저장 대화상자.
Item {
  id: dialogs
  function openFolder() { folderDialog.open() }
  function openFilelist() { filelistDialog.open() }
  function openFiles() { filesDialog.open() }
  function openExcel() {
    if (hierExtractor.ui.excelUrl) {
      excelDialog.currentFile = hierExtractor.ui.excelUrl
    }
    excelDialog.open()
  }
  function openTree() {
    if (hierExtractor.ui.treeUrl) {
      treeDialog.currentFile = hierExtractor.ui.treeUrl
    }
    treeDialog.open()
  }
  function openF() {
    if (hierExtractor.ui.fUrl) {
      fDialog.currentFile = hierExtractor.ui.fUrl
    }
    fDialog.open()
  }
  function openSyntax() {
    if (hierExtractor.ui.syntaxUrl) {
      syntaxDialog.currentFile = hierExtractor.ui.syntaxUrl
    }
    syntaxDialog.open()
  }

  FolderDialog {
    id: folderDialog
    title: "RTL 폴더 열기 (.v/.sv/.vh/.svh · .f)"
    onAccepted: hierExtractor.openFolder(selectedFolder)
  }
  FileDialog {
    id: filelistDialog
    title: ".f filelist 열기"
    nameFilters: ["Filelist (*.f)", "모든 파일 (*)"]
    onAccepted: hierExtractor.openFilelist(selectedFile)
  }
  FileDialog {
    id: filesDialog
    title: "Verilog/SystemVerilog 파일 선택 (여러 개 가능)"
    fileMode: FileDialog.OpenFiles
    nameFilters: ["Verilog (*.v *.sv *.vh *.svh)", "모든 파일 (*)"]
    onAccepted: hierExtractor.openFiles(selectedFiles)
  }
  FileDialog {
    id: excelDialog
    title: "계층 Excel 저장 (4시트 .xlsx)"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "xlsx"
    nameFilters: ["Excel 통합 문서 (*.xlsx)"]
    onAccepted: hierExtractor.saveExcel(selectedFile)
  }
  FileDialog {
    id: treeDialog
    title: "트리 .txt 저장"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "txt"
    nameFilters: ["텍스트 (*.txt)"]
    onAccepted: hierExtractor.saveTreeTxt(selectedFile)
  }
  FileDialog {
    id: fDialog
    title: "사용 파일만 .f 저장"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "f"
    nameFilters: ["Filelist (*.f)"]
    onAccepted: hierExtractor.saveUsedF(selectedFile)
  }
  FileDialog {
    id: syntaxDialog
    title: "폴더 전체 문법 검사 → .txt 저장"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "txt"
    nameFilters: ["텍스트 (*.txt)"]
    onAccepted: hierExtractor.saveSyntaxTxt(selectedFile)
  }
}
