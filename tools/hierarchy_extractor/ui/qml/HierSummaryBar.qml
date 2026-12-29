import QtQuick
import QtQuick.Layouts

// ② 추출 요약 칩(프레임리스): Top · 인스턴스 · 깊이 · 모듈 · 오류/경고 · 시간.
Item {
  id: bar
  property var ui: ({})
  readonly property var chips: [
    ["Top", bar.ui.selectedTop || "-"],
    ["인스턴스", String(bar.ui.totalInstances || 0)],
    ["최대 깊이", String(bar.ui.maxDepth || 0)],
    ["정의 모듈", String(bar.ui.moduleCount || 0)],
    ["오류/경고", (bar.ui.errorCount || 0) + " / " + (bar.ui.warningCount || 0)],
    ["미연결 파일", String(bar.ui.unconnectedCount || 0)],
    ["소요", bar.ui.elapsedText || "-"]
  ]

  implicitHeight: chipsCol.implicitHeight + 8

  ColumnLayout {
    id: chipsCol
    anchors.fill: parent
    anchors.margins: 4
    spacing: 5
    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Text {
        text: bar.ui.inputLabel || ""
        color: Theme.textMain
        font.pixelSize: 13
        font.bold: true
        Layout.maximumWidth: 180
        elide: Text.ElideRight
      }
      Row {
        spacing: 6
        Repeater {
          model: bar.chips
          delegate: Rectangle {
            radius: 8
            implicitHeight: 24
            implicitWidth: chipText.implicitWidth + 16
            color: "#16FFFFFF"
            border.width: 1
            border.color: "#24FFFFFF"
            Text {
              id: chipText
              anchors.centerIn: parent
              text: modelData[0] + " " + modelData[1]
              color: Theme.textBody
              font.pixelSize: 11
            }
          }
        }
      }
      Item { Layout.fillWidth: true }
    }
    Text {
      Layout.fillWidth: true
      text: (bar.ui.savedNote || "").length > 0
            ? "✓ " + bar.ui.savedNote : (bar.ui.statusText || "")
      color: (bar.ui.savedNote || "").length > 0
             ? Theme.success : Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideRight
    }
  }
}
