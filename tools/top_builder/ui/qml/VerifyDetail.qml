import QtQuick
import QtQuick.Layouts

// 선택한 검증 행의 상세: 기대/실제·메시지·엑셀 행·top.v 줄.
GlassPanel {
  id: detail
  property var entry: null
  Layout.fillWidth: true
  implicitHeight: col.implicitHeight + 20
  visible: detail.entry !== null && detail.entry !== undefined
  ColumnLayout {
    id: col
    anchors.fill: parent
    anchors.margins: 10
    spacing: 3
    Text {
      text: detail.entry ? (detail.entry.status + " · "
            + detail.entry.label + " · " + detail.entry.target) : ""
      color: detail.entry && detail.entry.isFail === true ? Theme.danger
             : Theme.textMain
      font.pixelSize: 12
      font.bold: true
      Layout.fillWidth: true
      wrapMode: Text.WrapAnywhere
    }
    Text {
      text: detail.entry
            ? ("기대: " + (detail.entry.expected || "-")
               + " / 실제: " + (detail.entry.actual || "-")) : ""
      color: Theme.textBody
      font.pixelSize: 11
      wrapMode: Text.WrapAnywhere
      Layout.fillWidth: true
    }
    Text {
      text: detail.entry ? (detail.entry.message || "") : ""
      color: Theme.textMain
      font.pixelSize: 11
      wrapMode: Text.WordWrap
      Layout.fillWidth: true
    }
    Text {
      text: detail.entry
            ? ("위치: " + ((detail.entry.where || "").length > 0
               ? detail.entry.where : "엑셀 행 없음")
               + (detail.entry.topLine > 0
                  ? (" · top.v:" + detail.entry.topLine) : "")) : ""
      color: Theme.textDim
      font.pixelSize: 10
      wrapMode: Text.WrapAnywhere
      Layout.fillWidth: true
    }
  }
}
