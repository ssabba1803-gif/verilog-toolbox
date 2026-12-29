import QtQuick
import QtQuick.Controls

// 순백 프레임리스 de / APB(PSEL) 연결도 미리보기.
Rectangle {
  id: panel
  property var ui: topBuilder.ui
  readonly property bool hasDiagram: (panel.ui.diagramUrl || "").length > 0
      && panel.ui.diagramHas === true
  signal pptCopyRequested()

  color: "#FFFFFF"
  radius: Theme.radius
  clip: true

  Image {
    anchors.fill: parent
    anchors.margins: 4
    source: panel.hasDiagram ? (panel.ui.diagramUrl || "") : ""
    fillMode: Image.PreserveAspectFit
    asynchronous: false
    cache: false
    smooth: true
  }
  Text {
    visible: !panel.hasDiagram
    anchors.centerIn: parent
    width: Math.min(parent.width - 60, 480)
    horizontalAlignment: Text.AlignHCenter
    wrapMode: Text.Wrap
    font.pixelSize: 13
    color: "#64748B"
    text: "de / APB(PSEL) 신호 연결이 없습니다.\n"
          + "Signal Name 또는 Top Net Name에 de 또는 PSEL이 들어간 "
          + "연결만 연결도로 그립니다."
  }
  CanvasCopyButton {
    anchors.right: parent.right
    anchors.top: parent.top
    anchors.margins: 8
    enabled: panel.hasDiagram
    tip: "PPT 복사 (연결도 SVG)"
    onClicked: panel.pptCopyRequested()
  }
  Text {
    visible: panel.hasDiagram
    anchors.right: parent.right
    anchors.bottom: parent.bottom
    anchors.margins: 10
    font.pixelSize: 11
    color: "#475569"
    text: "de " + (panel.ui.diagramDe || 0)
          + " · APB(PSEL) " + (panel.ui.diagramApb || 0)
          + " · 다중 " + (panel.ui.diagramMulti || 0)
          + " · 미연결 " + (panel.ui.diagramUnconn || 0)
  }
}
