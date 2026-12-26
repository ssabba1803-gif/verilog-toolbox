import QtQuick
import QtQuick.Dialogs

Item {
  id: dialogs
  function openExcel() { openDialog.open() }
  function openTemplate() { templateDialog.open() }
  function openVerilog() { saveDialog.open() }
  function openHeader() {
    var url = apbReg.ui.suggestedHeaderUrl || ""
    if (url.length > 0) { headerDialog.currentFile = url }
    headerDialog.open()
  }
  function openSpec() {
    var url = apbReg.ui.suggestedSpecUrl || ""
    if (url.length > 0) { specDialog.currentFile = url }
    specDialog.open()
  }

  FileDialog {
    id: openDialog
    title: "APB 레지스터 맵 Excel 열기"
    nameFilters: ["Excel 통합 문서 (*.xlsx)", "모든 파일 (*)"]
    onAccepted: apbReg.openFile(selectedFile)
  }
  FileDialog {
    id: templateDialog
    title: "템플릿 저장 위치"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "xlsx"
    nameFilters: ["Excel 통합 문서 (*.xlsx)"]
    onAccepted: apbReg.downloadTemplate(selectedFile)
  }
  FileDialog {
    id: saveDialog
    title: "Verilog 파일 저장"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "v"
    nameFilters: ["Verilog (*.v)"]
    onAccepted: apbReg.saveVerilog(selectedFile)
  }
  FileDialog {
    id: headerDialog
    title: "C 헤더 파일 저장 (.h)"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "h"
    nameFilters: ["C header (*.h)"]
    onAccepted: apbReg.saveCHeader(selectedFile)
  }
  FileDialog {
    id: specDialog
    title: "레지스터 사양서 저장 (.html / .md)"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "html"
    nameFilters: ["HTML (*.html)", "Markdown (*.md)"]
    onAccepted: apbReg.saveSpecDoc(selectedFile)
  }
}
