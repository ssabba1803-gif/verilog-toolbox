import QtQuick
import QtQuick.Layouts

// 그래프 요약 한 줄: Top · 인스턴스/신호/포트 수 + 상태/오류 문구.
RowLayout {
  id: row
  property var ui: ({})

  spacing: 8
  Text {
    text: "Top " + (row.ui.topName || "-")
    color: Theme.textMain
    font.pixelSize: 12
    font.bold: true
  }
  Text {
    text: "인스턴스 " + (row.ui.instanceCount || 0)
          + " · 신호 " + (row.ui.signalCount || 0)
          + " · 포트 연결 " + (row.ui.endpointCount || 0)
    color: Theme.textBody
    font.pixelSize: 11
  }
  Item { Layout.fillWidth: true }
  Text {
    Layout.fillWidth: true
    horizontalAlignment: Text.AlignRight
    text: (row.ui.errorText || "").length > 0
          ? row.ui.errorText : (row.ui.statusText || "")
    color: (row.ui.errorText || "").length > 0
           ? Theme.danger : Theme.textDim
    font.pixelSize: 11
    elide: Text.ElideRight
  }
}
