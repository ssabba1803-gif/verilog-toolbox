import QtQuick
import QtQuick.Dialogs

// 바이패스 모듈 빌더 파일 선택/저장 대화상자.
Item {
  id: dialogs
  function openVerilog() { vDialog.open() }
  function openExcel() { xDialog.open() }
  function openSave() {
    var url = bypassBuilder.ui.suggestedUrl || ""
    if (url.length > 0) { saveDialog.currentFile = url }
    saveDialog.open()
  }
  function openTemplate() {
    var url = bypassBuilder.ui.templateSuggestedUrl || ""
    if (url.length > 0) { tplDialog.currentFile = url }
    tplDialog.open()
  }

  FileDialog {
    id: vDialog
    title: "Verilog(.v) 파일 열기"
    nameFilters: ["Verilog (*.v)", "모든 파일 (*)"]
    onAccepted: bypassBuilder.openFile(selectedFile)
  }
  FileDialog {
    id: xDialog
    title: "Port Extractor 5열 / Bypass 6열 Excel(.xlsx) 열기"
    nameFilters: ["Excel 통합 문서 (*.xlsx)", "모든 파일 (*)"]
    onAccepted: bypassBuilder.openFile(selectedFile)
  }
  FileDialog {
    id: saveDialog
    title: "바이패스 모듈 저장 (<모듈명>_bypass.v)"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "v"
    nameFilters: ["Verilog (*.v)"]
    onAccepted: bypassBuilder.saveVerilog(selectedFile)
  }
  FileDialog {
    id: tplDialog
    title: "6열 Bypass 템플릿 저장"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "xlsx"
    nameFilters: ["Excel 통합 문서 (*.xlsx)"]
    onAccepted: bypassBuilder.saveTemplate(selectedFile)
  }
}
