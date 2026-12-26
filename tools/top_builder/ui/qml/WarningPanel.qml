import QtQuick
import QtQuick.Layouts

GlassPanel {
  id: panel
  property int warningCount: 0
  property var warnings: []
  property var notes: []

  visible: panel.warningCount > 0 || panel.notes.length > 0
  implicitHeight: col.implicitHeight + 20

  ColumnLayout {
    id: col
    anchors.fill: parent
    anchors.margins: 10
    spacing: 4

    Text {
      visible: panel.warningCount > 0
      text: "▲ 클럭/리셋 참고 경고 " + panel.warningCount
            + "건 — 합성·정밀 CDC 검사가 아닙니다"
      color: Theme.warn
      font.pixelSize: 12
      font.bold: true
      Layout.fillWidth: true
    }
    Repeater {
      model: panel.warnings
      delegate: Text {
        text: "• " + (modelData ? modelData.text : "")
        color: Theme.textBody
        font.pixelSize: 11
        wrapMode: Text.Wrap
        Layout.fillWidth: true
      }
    }
    Repeater {
      model: panel.notes
      delegate: Text {
        text: "• 자동 매칭 보류: " + modelData
        color: Theme.warn
        font.pixelSize: 11
        wrapMode: Text.Wrap
        Layout.fillWidth: true
      }
    }
  }
}
