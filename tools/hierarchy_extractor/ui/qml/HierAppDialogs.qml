import QtQuick
import QtQuick.Dialogs

// Hierarchy Extractor 폴더 선택/저장 대화상자.
Item {
  id: dialogs
  function openFolder() { folderDialog.open() }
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
  function openSyntax() {
    if (hierExtractor.ui.syntaxUrl) {
      syntaxDialog.currentFile = hierExtractor.ui.syntaxUrl
    }
    syntaxDialog.open()
  }

  FolderDialog {
    id: folderDialog
    title: "RTL 폴더 열기 (.v/.sv/.vh/.svh)"
    onAccepted: hierExtractor.openFolder(selectedFolder)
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
    id: syntaxDialog
    title: "폴더 전체 문법 검사 → .txt 저장"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "txt"
    nameFilters: ["텍스트 (*.txt)"]
    onAccepted: hierExtractor.saveSyntaxTxt(selectedFile)
  }
}
