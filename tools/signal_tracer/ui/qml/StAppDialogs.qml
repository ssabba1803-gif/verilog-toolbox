import QtQuick
import QtQuick.Dialogs

// Signal Tracer 파일 선택/저장 대화상자.
Item {
  id: dialogs
  function openFolder() { folderDialog.open() }
  function savePptx() {
    if (signalTracer.ui.pptxUrl) {
      pptxDialog.currentFile = signalTracer.ui.pptxUrl
    }
    pptxDialog.open()
  }

  FolderDialog {
    id: folderDialog
    title: "RTL 폴더 열기 (Hierarchy Extractor 캐시 없이 직접 파싱)"
    onAccepted: signalTracer.openFolder(selectedFolder)
  }
  FileDialog {
    id: pptxDialog
    title: "PPTX 저장 (네이티브 편집 가능 4:3 .pptx)"
    fileMode: FileDialog.SaveFile
    defaultSuffix: "pptx"
    nameFilters: ["PowerPoint (*.pptx)"]
    onAccepted: signalTracer.savePptx(selectedFile)
  }
}
