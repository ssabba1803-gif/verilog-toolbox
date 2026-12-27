import QtQuick
import QtQuick.Dialogs

// 메모리 래퍼 생성기 파일 선택/저장 대화상자.
Item {
  id: dialogs
  function openExcel() { xDialog.open() }
  function openTemplate() {
    var url = memWrapper.ui.templateSuggestedUrl || ""
    if (url.length > 0) { tplDialog.currentFile = url }
    tplDialog.open()
  }
  function openSaveAll() {
    var url = memWrapper.ui.suggestedUrl || ""
    if (url.length > 0) { saveDialog.currentFile = url }
    saveDialog.open()
  }
  function openConvert() {
    initDialog.open()
  }

  FileDialog {
    id: xDialog
    title: "메모리 래퍼 Excel(.xlsx) 열기"
    nameFilters: ["Excel 통합 문서 (*.xlsx)", "모든 파일 (*)"]
    onAccepted: memWrapper.openFile(selectedFile)
  }
  FileDialog {
    id: tplDialog
    title: "메모리 래퍼 템플릿 저장 (.xlsx, 5종 예시)"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "xlsx"
    nameFilters: ["Excel 통합 문서 (*.xlsx)"]
    onAccepted: memWrapper.saveTemplate(selectedFile)
  }
  FileDialog {
    id: saveDialog
    title: "래퍼 + TCL + 초기값 저장 (<모듈명>.v 와 같은 폴더에 저장)"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "v"
    nameFilters: ["Verilog (*.v)"]
    onAccepted: memWrapper.saveAll(selectedFile)
  }
  FileDialog {
    id: initDialog
    title: ".hex ↔ .coe 변환할 초기값 파일 열기"
    nameFilters: ["초기값 파일 (*.hex *.coe)", "모든 파일 (*)"]
    onAccepted: memWrapper.convertInit(selectedFile)
  }
}
