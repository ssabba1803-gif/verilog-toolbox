import QtQuick
import QtQuick.Layouts

// 예전 맵 / 새 맵 파일 선택 + [비교] 실행 줄.
ColumnLayout {
  id: files
  property var ui: ({})
  spacing: 8

  MapDiffFileRow {
    Layout.fillWidth: true
    label: "예전 맵 (기준)"
    fileName: files.ui.oldName || ""
    filePath: files.ui.oldPath || ""
    buttonText: "예전 맵 선택"
    dialogTitle: "예전 Address Map Excel 선택"
    onFilePicked: function (url) { apbDiffer.setOldFile(url) }
  }
  MapDiffFileRow {
    Layout.fillWidth: true
    label: "새 맵 (비교 대상)"
    fileName: files.ui.newName || ""
    filePath: files.ui.newPath || ""
    buttonText: "새 맵 선택"
    dialogTitle: "새 Address Map Excel 선택"
    onFilePicked: function (url) { apbDiffer.setNewFile(url) }
  }
  RowLayout {
    Layout.fillWidth: true
    spacing: 10
    Text {
      text: files.ui.statusText || ""
      color: Theme.textBody
      font.pixelSize: 12
      elide: Text.ElideRight
      Layout.fillWidth: true
    }
    PillButton {
      text: "비교"
      primary: true
      enabled: (files.ui.oldPath || "").length > 0
               && (files.ui.newPath || "").length > 0
      onClicked: apbDiffer.runDiff()
    }
  }
}
