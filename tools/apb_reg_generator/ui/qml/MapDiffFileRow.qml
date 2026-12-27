import QtQuick
import QtQuick.Dialogs
import QtQuick.Layouts

// 맵 비교 다이얼로그의 파일 한 줄: 이름(강조) + 경로(흐림) + 선택 버튼.
RowLayout {
  id: row
  property string label: ""
  property string fileName: ""
  property string filePath: ""
  property string buttonText: "파일 선택"
  property string dialogTitle: "Excel 선택"
  signal filePicked(url fileUrl)

  spacing: 10

  FileDialog {
    id: dialog
    title: row.dialogTitle
    nameFilters: ["Excel 통합 문서 (*.xlsx)", "모든 파일 (*)"]
    onAccepted: row.filePicked(selectedFile)
  }

  ColumnLayout {
    Layout.fillWidth: true
    spacing: 1
    Text {
      text: row.label
      color: Theme.textDim
      font.pixelSize: 11
    }
    Text {
      text: row.fileName.length > 0 ? row.fileName : "아직 선택하지 않음"
      color: row.fileName.length > 0 ? Theme.textMain : Theme.warn
      font.pixelSize: 13
      font.bold: true
      elide: Text.ElideMiddle
      Layout.fillWidth: true
    }
    Text {
      text: row.filePath
      color: Theme.textDim
      font.pixelSize: 10
      elide: Text.ElideMiddle
      Layout.fillWidth: true
    }
  }
  PillButton {
    text: row.buttonText
    onClicked: dialog.open()
  }
}
