import QtQuick
import QtQuick.Layouts

// Mem 오류 카드: 3단 배지 목록(원인·해결) 또는 단일 오류 문장을 보여 준다.
GlassPanel {
  id: card
  property var ui: ({})
  visible: (ui.errorText || "").length > 0 || (ui.errorCount || 0) > 0
  implicitHeight: body.implicitHeight + 20
  ColumnLayout {
    id: body
    anchors.fill: parent
    anchors.margins: 10
    spacing: 4
    Text {
      visible: (card.ui.errorCount || 0) > 0
      text: "⛔ 오류 " + (card.ui.errorCount || 0)
            + "건 — 고치면 미리보기가 만들어집니다"
      color: Theme.danger
      font.pixelSize: 12
      font.bold: true
      Layout.fillWidth: true
    }
    Repeater {
      model: (card.ui.errors || []).slice(0, 3)
      delegate: ColumnLayout {
        Layout.fillWidth: true
        spacing: 2
        Text {
          text: (modelData.hint || "") + " " + (modelData.where || "")
          color: Theme.danger
          font.family: Theme.mono
          font.pixelSize: 11
          wrapMode: Text.WrapAnywhere
          Layout.fillWidth: true
        }
        Text {
          text: "원인: " + (modelData.cause || "")
          color: Theme.textMain
          font.pixelSize: 12
          wrapMode: Text.WordWrap
          Layout.fillWidth: true
        }
        Text {
          text: "해결: " + (modelData.action || "")
          color: Theme.textBody
          font.pixelSize: 11
          wrapMode: Text.WordWrap
          Layout.fillWidth: true
        }
      }
    }
    Text {
      visible: (card.ui.errorCount || 0) > 3
      text: "… 외 " + ((card.ui.errorCount || 0) - 3) + "건"
      color: Theme.textDim
      font.pixelSize: 11
    }
    Text {
      visible: (card.ui.errors || []).length === 0
      text: card.ui.errorText || ""
      color: Theme.danger
      font.pixelSize: 12
      wrapMode: Text.WordWrap
      Layout.fillWidth: true
    }
  }
}
