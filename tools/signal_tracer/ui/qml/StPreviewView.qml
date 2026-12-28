import QtQuick
import QtQuick.Controls

// 연결도 SVG 미리보기 창: Ctrl+휠 50~300% 확대·축소, 확대 시 드래그/스크롤 이동.
Rectangle {
  id: viewport
  property string source: ""
  property real zoom: 1.0
  signal zoomChangedByUser()

  radius: 10
  color: "#FFFFFF"
  border.width: 1
  border.color: "#30FFFFFF"
  clip: true

  onSourceChanged: viewport.zoom = 1.0

  function setZoom(z) {
    var nz = Math.max(0.5, Math.min(3.0, z))
    viewport.zoom = Math.round(nz * 100) / 100
  }
  function zoomBy(step) { setZoom(viewport.zoom + step) }
  function resetZoom() { setZoom(1.0) }

  Flickable {
    id: flick
    anchors.fill: parent
    anchors.margins: 4
    contentWidth: Math.max(width, width * viewport.zoom)
    contentHeight: Math.max(height, height * viewport.zoom)
    interactive: viewport.zoom > 1.0
    boundsBehavior: Flickable.StopAtBounds
    ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }
    ScrollBar.horizontal: ScrollBar { policy: ScrollBar.AsNeeded }
    Image {
      id: previewImg
      width: flick.width * viewport.zoom
      height: flick.height * viewport.zoom
      x: Math.max(0, (flick.width - width) / 2)
      y: Math.max(0, (flick.height - height) / 2)
      source: viewport.source
      fillMode: Image.PreserveAspectFit
      asynchronous: false
      cache: false
    }
    WheelHandler {
      acceptedModifiers: Qt.ControlModifier
      onWheel: function (event) {
        var d = event.angleDelta.y
        if (d === 0) { return }
        viewport.zoomBy(d > 0 ? 0.1 : -0.1)
        viewport.zoomChangedByUser()
        event.accepted = true
      }
    }
  }
  Text {
    anchors.centerIn: parent
    visible: previewImg.status !== Image.Ready
    text: "신호를 검색하고 [추적]을 누르면 여기에 4:3 연결도가 표시됩니다."
    color: "#667085"
    font.pixelSize: 13
  }
}
