import QtQuick
import QtQuick.Controls

// 상단 단일 ▶ 실행 버튼(보라 배경) — Top Gen RunStopButton과 같은 모양/크기.
// Port Extractor의 Excel 저장은 한 번에 끝나는 동기 저장이라 ■ 중단 상태는 없다.
Rectangle {
  id: btn
  property bool canRun: false
  property string tipText: "▶ 실행: 포트 추출 · Excel 저장"
  signal clicked()

  readonly property bool interactive: btn.canRun
  readonly property string tip: btn.tipText.length > 0
      ? btn.tipText : "▶ 실행: 포트 추출 · Excel 저장"

  width: 34
  height: 30
  radius: Theme.radiusButton
  color: !btn.interactive ? "#4C3B86"
      : (area.pressed ? Theme.accentPressed
         : (area.containsMouse ? Theme.accentHover : Theme.accentStrong))
  border.width: 1
  border.color: Theme.accent
  opacity: btn.interactive ? 1.0 : 0.55
  Behavior on color { ColorAnimation { duration: 90 } }

  ToolTip.visible: btn.tip.length > 0 && area.containsMouse
  ToolTip.delay: 350
  ToolTip.text: btn.tip

  Image {
    anchors.centerIn: parent
    width: 16
    height: 16
    source: "icons/play_white.svg"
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
