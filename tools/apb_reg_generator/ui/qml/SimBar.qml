import QtQuick
import QtQuick.Layouts

GlassPanel {
  id: bar
  property bool simEnabled: false
  property bool simRunning: false
  signal simToggled(bool value)
  signal runRequested()

  implicitHeight: 54

  RowLayout {
    anchors.fill: parent
    anchors.margins: 12
    spacing: 12
    ToggleSwitch {
      checked: bar.simEnabled
      enabled: !bar.simRunning
      onToggled: function (v) { bar.simToggled(v) }
    }
    Text {
      text: bar.simRunning ? "시뮬레이션 실행 중… (중단 가능)"
            : "시뮬레이션 검증 (로컬 iverilog/vvp, 기본 OFF)"
      color: Theme.textBody
      font.pixelSize: 12
      elide: Text.ElideRight
      Layout.fillWidth: true
    }
    PillButton {
      text: bar.simRunning ? "중단" : "시뮬레이션 실행"
      iconSource: bar.simRunning ? "icons/close_white.svg" : "icons/play.svg"
      tip: bar.simRunning ? "진행 중인 시뮬레이션 중단"
                          : "iverilog/vvp로 시뮬레이션 검증"
      highlight: bar.simEnabled || bar.simRunning
      onClicked: bar.runRequested()
    }
  }
}
