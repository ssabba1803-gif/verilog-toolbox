import QtQuick
import QtQuick.Layouts

// 일괄 Excel 저장 진행/요약(성공 N건 / 실패 M건) + 실패 사유 3단 오류 배지 목록.
ColumnLayout {
  id: status
  property var ui: ({})

  Layout.fillWidth: true
  spacing: 6

  RowLayout {
    Layout.fillWidth: true
    spacing: 10
    Text {
      Layout.fillWidth: true
      elide: Text.ElideRight
      color: Theme.textBody
      font.pixelSize: 12
      text: status.ui.busy === true
            ? (status.ui.progressText || "저장 중…")
            : (status.ui.done === true
               ? (status.ui.progressText || "")
               : "선택 " + (status.ui.selectedCount || 0)
                 + "개 · 체크한 파일만 일괄 저장합니다")
    }
    StatusBadge {
      visible: status.ui.done === true
      kind: (status.ui.failedCount || 0) > 0
            ? ((status.ui.successCount || 0) > 0 ? "warning" : "error")
            : "ok"
      label: status.ui.summaryText || ""
    }
  }
  Text {
    visible: (status.ui.failedText || "").length > 0
    Layout.fillWidth: true
    text: status.ui.failedText || ""
    color: Theme.danger
    font.pixelSize: 12
    wrapMode: Text.Wrap
  }
  Text {
    visible: (status.ui.warningText || "").length > 0
    Layout.fillWidth: true
    text: status.ui.warningText || ""
    color: Theme.warn
    font.pixelSize: 12
    wrapMode: Text.Wrap
  }
}
