import QtQuick
import QtQuick.Controls

// 순백 프레임리스 APB Demux 연결도(SubTop별 모듈 · 전체 개요).
Rectangle {
  id: panel
  property var ui: ({})
  readonly property bool hasDiagram: (panel.ui.diagramUrl || "").length > 0
      && panel.ui.diagramHas === true
  signal pptCopyRequested()

  color: "#FFFFFF"
  radius: Theme.radius
  clip: true

  Image {
    anchors.fill: parent
    anchors.margins: 6
    source: panel.hasDiagram ? (panel.ui.diagramUrl || "") : ""
    fillMode: Image.PreserveAspectFit
    asynchronous: false
    cache: false
    smooth: true
  }
  Text {
    visible: !panel.hasDiagram
    anchors.centerIn: parent
    width: Math.min(parent.width - 60, 420)
    horizontalAlignment: Text.AlignHCenter
    wrapMode: Text.Wrap
    font.pixelSize: 13
    color: "#64748B"
    text: "APB Demux 연결도가 없습니다.\n"
          + "올바른 주소 맵 Excel을 열면 여기에 표시됩니다."
  }
  CanvasCopyButton {
    anchors.right: parent.right
    anchors.top: parent.top
    anchors.margins: 8
    enabled: panel.hasDiagram
    tip: "PPT 복사 (연결도 SVG)"
    onClicked: panel.pptCopyRequested()
  }
}
