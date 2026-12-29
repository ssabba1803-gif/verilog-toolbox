import QtQuick
import QtQuick.Layouts

// 프레임리스 컴팩트 클럭/리셋 참고 경고 요약.
ColumnLayout {
  id: panel
  property int warningCount: 0
  property var warnings: []

  visible: panel.warningCount > 0
  spacing: 2

  Text {
    visible: panel.warningCount > 0
    text: "▲ 클럭/리셋 참고 경고 " + panel.warningCount
          + "건 — 합성·정밀 CDC 검사가 아닙니다"
    color: Theme.warn
    font.pixelSize: 11
    font.bold: true
    Layout.fillWidth: true
  }
  Repeater {
    model: panel.warnings
    delegate: Text {
      text: "• " + (modelData ? modelData.text : "")
      color: Theme.textBody
      font.pixelSize: 10
      wrapMode: Text.Wrap
      elide: Text.ElideRight
      Layout.fillWidth: true
    }
  }
}
