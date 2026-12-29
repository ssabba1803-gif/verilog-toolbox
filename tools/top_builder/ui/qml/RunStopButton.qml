import QtQuick
import QtQuick.Controls

// 상단 단일 ▶ 실행 / ■ 중단 토글 버튼(보라 배경).
Rectangle {
  id: btn
  property bool running: false
  property bool active: false
  property bool canRun: false
  readonly property bool interactive: btn.running
      || (btn.canRun && !btn.active)
  readonly property string tipText: btn.running
      ? "■ 중단: 실행 중인 단계·시뮬레이션을 안전하게 중단합니다"
      : "▶ 실행: 엑셀 다시 읽기 → Top 생성 → L1 → L2 → 외부 검증"
  signal clicked()

  width: 34
  height: 30
  radius: Theme.radiusButton
  color: !btn.interactive ? "#4C3B86"
      : (area.pressed ? Theme.accentPressed
         : (area.containsMouse ? Theme.accentHover : Theme.accentStrong))
  border.width: 1
  border.color: btn.running ? Theme.danger : Theme.accent
  opacity: btn.interactive ? 1.0 : 0.55
  Behavior on color { ColorAnimation { duration: 90 } }

  ToolTip.visible: btn.tipText.length > 0 && area.containsMouse
  ToolTip.delay: 350
  ToolTip.text: btn.tipText

  Image {
    anchors.centerIn: parent
    width: 16
    height: 16
    source: btn.running ? "icons/stop_white.svg" : "icons/play_white.svg"
    sourceSize.width: 32
    sourceSize.height: 32
    smooth: true
  }
  MouseArea {
    id: area
    anchors.fill: parent
    hoverEnabled: true
    enabled: btn.interactive
    cursorShape: Qt.PointingHandCursor
    onClicked: btn.clicked()
  }
}
