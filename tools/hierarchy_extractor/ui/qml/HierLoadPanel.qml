import QtQuick
import QtQuick.Layouts

// 폴더 로딩 진행 배너: 단계 · 경과 초 · LG 레드 진행 바 · [취소].
// 전체 화면을 가리지 않아 다른 도구로 바로 옮겨 다닐 수 있다.
GlassPanel {
  id: panel
  property var load: ({})
  signal cancelRequested()

  visible: (panel.load.state || "idle") !== "idle"
  implicitHeight: visible ? Math.max(body.implicitHeight + 18, 74) : 0

  ColumnLayout {
    id: body
    anchors.fill: parent
    anchors.leftMargin: 14
    anchors.rightMargin: 14
    anchors.topMargin: 8
    anchors.bottomMargin: 8
    spacing: 6

    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Text {
        text: panel.load.title || ""
        color: panel.load.state === "done" ? Theme.success : Theme.textMain
        font.pixelSize: 13
        font.bold: true
      }
      Item { Layout.fillWidth: true }
      Text {
        visible: panel.load.active === true
        text: panel.load.elapsed || "0.0s"
        color: Theme.textBody
        font.pixelSize: 12
        font.family: Theme.mono
      }
      PillButton {
        text: "취소"
        visible: panel.load.active === true
        implicitHeight: 28
        onClicked: panel.cancelRequested()
      }
    }

    HierLoadBar {
      Layout.fillWidth: true
      fraction: panel.load.fraction || 0
      running: panel.load.active === true
    }
    Text {
      visible: panel.load.active === true
               && (panel.load.detail || "").length > 0
      text: panel.load.detail || ""
      color: Theme.textBody
      font.pixelSize: 12
      Layout.fillWidth: true
      elide: Text.ElideRight
    }
    Text {
      visible: panel.load.active !== true
               && (panel.load.doneText || "").length > 0
      text: panel.load.doneText || ""
      color: panel.load.state === "done" ? Theme.success : Theme.warn
      font.pixelSize: 12
      font.bold: panel.load.state === "done"
      Layout.fillWidth: true
      elide: Text.ElideRight
    }
  }
}
