import QtQuick
import QtQuick.Dialogs

// TB 생성기 파일 선택/저장 대화상자.
Item {
  id: dialogs
  function openVerilog() { vDialog.open() }
  function openExcel() { xDialog.open() }
  function openSave() {
    var url = tbController.ui.suggestedUrl || ""
    if (url.length > 0) { saveDialog.currentFile = url }
    saveDialog.open()
  }

  FileDialog {
    id: vDialog
    title: "Verilog(.v / .sv) 파일 열기"
    nameFilters: ["Verilog (*.v *.sv)", "모든 파일 (*)"]
    onAccepted: tbController.openFile(selectedFile)
  }
  FileDialog {
    id: xDialog
    title: "Port Extractor 5열 Excel(.xlsx) 열기"
    nameFilters: ["Excel 통합 문서 (*.xlsx)", "모든 파일 (*)"]
    onAccepted: tbController.openFile(selectedFile)
  }
  FileDialog {
    id: saveDialog
    title: "테스트벤치 파일 저장 (tb_*.v)"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "v"
    nameFilters: ["Verilog (*.v)"]
    onAccepted: tbController.saveTestbench(selectedFile)
  }
}
