import QtQuick
import QtQuick.Dialogs

// Stub Gen 파일 열기/저장 대화상자.
Item {
  id: dialogs
  function openVerilog() { vDialog.open() }
  function openSave() {
    var url = stubGen.ui.suggestedUrl || ""
    if (url.length > 0) { saveDialog.currentFile = url }
    saveDialog.open()
  }

  FileDialog {
    id: vDialog
    title: "Verilog(.v) 모듈 파일 열기"
    nameFilters: ["Verilog (*.v *.sv)", "모든 파일 (*)"]
    onAccepted: stubGen.openFile(selectedFile)
  }
  FileDialog {
    id: saveDialog
    title: "스텁 Verilog 저장 (원본명_stub.v)"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "v"
    nameFilters: ["Verilog (*.v)"]
    onAccepted: stubGen.saveStub(selectedFile)
  }
}
