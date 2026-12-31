import QtQuick
import QtQuick.Controls

// 순백 프레임리스 de / APB(PSEL) 연결도 미리보기.
// Ctrl+휠(커서 기준) 확대·축소 · 휠 스크롤 · 더블클릭 100% 리셋.
Rectangle {
  id: panel
  objectName: "diagramPanel"
  property var ui: topBuilder.ui
  readonly property bool hasDiagram: (panel.ui.diagramUrl || "").length > 0
      && panel.ui.diagramHas === true
  property real zoom: 1.0
  readonly property real minZoom: 0.25
  readonly property real maxZoom: 4.0
  readonly property real dpr: panel.window ? panel.window.devicePixelRatio : 1
  signal pptCopyRequested()

  color: "#FFFFFF"
  radius: Theme.radius
  clip: true

  function setZoom(z, px, py) {
    const nz = Math.max(panel.minZoom, Math.min(panel.maxZoom, z))
    if (Math.abs(nz - panel.zoom) < 0.0005) { return }
    const oldW = Math.max(1, view.width * panel.zoom)
    const oldH = Math.max(1, view.height * panel.zoom)
    const nx = (view.contentX + px) / oldW
    const ny = (view.contentY + py) / oldH
    panel.zoom = nz
    const nw = Math.max(1, view.width * panel.zoom)
    const nh = Math.max(1, view.height * panel.zoom)
    const mx = Math.max(0, nw - view.width)
    const my = Math.max(0, nh - view.height)
    view.contentX = Math.max(0, Math.min(mx, nx * nw - px))
    view.contentY = Math.max(0, Math.min(my, ny * nh - py))
  }

  function stepZoom(dir) {
    const z = dir > 0 ? panel.zoom * 1.25 : panel.zoom / 1.25
    panel.setZoom(z, view.width / 2, view.height / 2)
  }

  function resetZoom() {
    panel.zoom = 1.0
    view.contentX = 0
    view.contentY = 0
  }

  Flickable {
    id: view
    objectName: "diagramView"
    anchors.fill: parent
    anchors.margins: 4
    clip: true
    boundsBehavior: Flickable.StopAtBounds
    contentWidth: Math.max(width, img.width)
    contentHeight: Math.max(height, img.height)

    Image {
      id: img
      x: Math.max(0, (view.width - width) / 2)
      y: Math.max(0, (view.height - height) / 2)
      width: Math.max(1, view.width * panel.zoom)
      height: Math.max(1, view.height * panel.zoom)
      source: panel.hasDiagram ? (panel.ui.diagramUrl || "") : ""
      fillMode: Image.PreserveAspectFit
      asynchronous: false
      cache: false
      smooth: true
      // 확대 배율만큼 SVG를 다시 래스터화해 선·글자가 흐려지지 않게 한다.
      sourceSize.width: Math.max(1, Math.ceil(width * panel.dpr))
      sourceSize.height: Math.max(1, Math.ceil(height * panel.dpr))
      onSourceChanged: panel.resetZoom()
    }
    TapHandler {
      onDoubleTapped: panel.resetZoom()
    }
    WheelHandler {
      acceptedModifiers: Qt.ControlModifier
      onWheel: function (event) {
        const step = Math.pow(1.2, event.angleDelta.y / 120)
        panel.setZoom(panel.zoom * step, event.x, event.y)
        event.accepted = true
      }
    }
    WheelHandler {
      acceptedModifiers: Qt.ShiftModifier
      onWheel: function (event) {
        const d = event.angleDelta.y !== 0 ? event.angleDelta.y
                                          : event.angleDelta.x
        view.contentX -= d
        event.accepted = true
      }
    }
    WheelHandler {
      acceptedModifiers: Qt.NoModifier
      onWheel: function (event) {
        view.contentY -= event.angleDelta.y
        event.accepted = true
      }
    }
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
          + "Signal Name 또는 Top Net Name의 de 토큰(de·de_·_de·de0)이나 "
          + "PSEL이 있는 연결만 연결도로 그립니다."
  }
  CanvasCopyButton {
    anchors.right: parent.right
    anchors.top: parent.top
    anchors.margins: 8
    enabled: panel.hasDiagram
    tip: "PPT 복사 (연결도 SVG)"
    onClicked: panel.pptCopyRequested()
  }
  ZoomBadge {
    visible: panel.hasDiagram
    anchors.left: parent.left
    anchors.bottom: parent.bottom
    anchors.margins: 8
    zoom: panel.zoom
    minZoom: panel.minZoom
    maxZoom: panel.maxZoom
    onZoomIn: panel.stepZoom(1)
    onZoomOut: panel.stepZoom(-1)
    onResetRequested: panel.resetZoom()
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
