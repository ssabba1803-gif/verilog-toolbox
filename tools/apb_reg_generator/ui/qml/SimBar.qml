import QtQuick
import QtQuick.Layouts

GlassPanel {
  id: bar
  property bool simEnabled: false
  signal simToggled(bool value)
  signal runRequested()

  implicitHeight: 54

  RowLayout {
    anchors.fill: parent
    anchors.margins: 12
    spacing: 12
    ToggleSwitch {
      checked: bar.simEnabled
      onToggled: function (v) { bar.simToggled(v) }
    }
    Text {
      text: "시뮬레이션 검증 (로컬 iverilog/vvp, 기본 OFF)"
      color: Theme.textBody
      font.pixelSize: 12
      elide: Text.ElideRight
      Layout.fillWidth: true
    }
    PillButton {
      text: "시뮬레이션 실행"
      iconSource: "icons/play.svg"
      tip: "iverilog/vvp로 시뮬레이션 검증"
      highlight: bar.simEnabled
      onClicked: bar.runRequested()
    }
  }
}
