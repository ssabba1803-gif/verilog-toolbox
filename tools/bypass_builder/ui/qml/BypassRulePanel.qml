import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// ② 규칙 미리보기: output 포트별 직결/PREADY=1/0/상수 배지와 생성문.
GlassPanel {
  id: panel
  property var ui: ({})
  property var rules: []

  implicitHeight: Math.min(rules.length * 32 + 62, 300)

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 12
    spacing: 6
    RowLayout {
      Layout.fillWidth: true
      spacing: 10
      Text {
        text: "② 규칙 미리보기"
        color: Theme.textMain
        font.pixelSize: 13
        font.bold: true
      }
      Text {
        text: "직결 " + (panel.ui.directCount || 0)
              + " · PREADY=1 " + (panel.ui.preadyCount || 0)
              + " · 0 " + (panel.ui.zeroCount || 0)
              + " · 상수 " + (panel.ui.constCount || 0)
        color: Theme.textBody
        font.pixelSize: 11
      }
      Text {
        text: "output " + (panel.ui.outputCount || 0) + "개 · input "
              + (panel.ui.inputCount || 0) + "개"
        color: Theme.textDim
        font.pixelSize: 11
        Layout.fillWidth: true
        horizontalAlignment: Text.AlignRight
      }
    }
    ListView {
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      spacing: 4
      model: panel.rules
      delegate: BypassRuleRow {}
    }
    Text {
      visible: panel.rules.length === 0
      text: "output 포트가 없으면 생성할 assign 규칙이 없습니다."
      color: Theme.textDim
      font.pixelSize: 11
    }
  }
}
