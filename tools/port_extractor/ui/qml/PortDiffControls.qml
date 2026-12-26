import QtQuick
import QtQuick.Layouts
import QtQuick.Dialogs

ColumnLayout {
  id: controls
  spacing: 10

  RowLayout {
    Layout.fillWidth: true
    spacing: 8
    PillButton {
      text: "이전 .v 선택"
      enabled: portDiffer.ui.diffBusy !== true
      onClicked: oldDialog.open()
    }
    Text {
      text: portDiffer.ui.diffOldLabel || "(이전 파일 선택 안 됨)"
      color: Theme.textBody
      font.pixelSize: 12
      elide: Text.ElideMiddle
      Layout.fillWidth: true
    }
    PillButton {
      text: "새 .v 선택"
      enabled: portDiffer.ui.diffBusy !== true
      onClicked: newDialog.open()
    }
    Text {
      text: portDiffer.ui.diffNewLabel || "(새 파일 선택 안 됨)"
      color: Theme.textBody
      font.pixelSize: 12
      elide: Text.ElideMiddle
      Layout.fillWidth: true
    }
  }

  RowLayout {
    Layout.fillWidth: true
    spacing: 10
    PillButton {
      text: portDiffer.ui.diffBusy === true ? "비교 중…" : "비교 실행"
      primary: true
      enabled: portDiffer.ui.diffBusy !== true
      onClicked: portDiffer.runDiff()
    }
    PillButton {
      text: "결과 복사"
      enabled: portDiffer.ui.diffDone === true
      onClicked: portDiffer.copyDiff()
    }
  }

  Text {
    visible: (portDiffer.ui.diffError || "").length > 0
    text: portDiffer.ui.diffError || ""
    color: Theme.danger
    font.pixelSize: 12
    wrapMode: Text.Wrap
    Layout.fillWidth: true
  }
  Text {
    visible: (portDiffer.ui.diffSummary || "").length > 0
    text: portDiffer.ui.diffSummary || ""
    color: Theme.textBody
    font.pixelSize: 12
    wrapMode: Text.Wrap
    Layout.fillWidth: true
  }
  Text {
    visible: (portDiffer.ui.diffCopyNote || "").length > 0
    text: portDiffer.ui.diffCopyNote || ""
    color: Theme.accent
    font.pixelSize: 12
    Layout.fillWidth: true
  }

  FileDialog {
    id: oldDialog
    title: "이전 Verilog 파일 선택"
    nameFilters: ["Verilog (*.v)", "모든 파일 (*)"]
    onAccepted: portDiffer.setDiffOldFile(selectedFile)
  }
  FileDialog {
    id: newDialog
    title: "새 Verilog 파일 선택"
    nameFilters: ["Verilog (*.v)", "모든 파일 (*)"]
    onAccepted: portDiffer.setDiffNewFile(selectedFile)
  }
}
