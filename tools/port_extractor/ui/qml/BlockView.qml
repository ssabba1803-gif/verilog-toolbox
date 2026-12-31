import QtQuick
import QtQuick.Controls
import QtQuick.Window

// 흰 4:3 블록도 캔버스: 테두리 없이 흰 바탕에 맞추고 Ctrl+휠 50~300% 확대.
Rectangle {
  id: viewport
  objectName: "blockView"
  property string source: ""
  property string resetKey: ""
  property real zoom: 1.0

  color: "#FFFFFF"
  clip: true

  // SVG를 표시 크기 그대로(픽셀 1:1) 굽고 늘리면 신호명이 흐려진다.
  // 표시 크기의 1.5배로 래스터화하고 Qt가 devicePixelRatio를 곱하므로
  // 고해상도·확대에서도 선명하다. 드래그 중 매 픽셀 다시 굽지 않도록
  // 128px 단위로 올림하고 물리 폭 2880px(화면 4K) 상한을 둔다.
  readonly property real dpr: Screen.devicePixelRatio || 1
  readonly property int rasterWidth: {
    var want = Math.ceil(width * 1.5 / 128) * 128
    var cap = Math.floor(2880 / dpr / 128) * 128
    return Math.max(512, Math.min(want, cap))
  }

  onResetKeyChanged: viewport.zoom = 1.0

  function setZoom(z) {
    var nz = Math.max(0.5, Math.min(3.0, z))
    viewport.zoom = Math.round(nz * 100) / 100
  }
  function zoomBy(step) { setZoom(viewport.zoom + step) }
  function resetZoom() { setZoom(1.0) }
  function fitZoom() { setZoom(1.0) }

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
      id: blockImg
      readonly property real fitW: Math.min(flick.width,
                                           flick.height * 4 / 3)
      width: fitW * viewport.zoom
      height: width * 3 / 4
      x: Math.max(0, (flick.width - width) / 2)
      y: Math.max(0, (flick.height - height) / 2)
      source: viewport.source
      sourceSize.width: viewport.rasterWidth
      sourceSize.height: Math.round(viewport.rasterWidth * 3 / 4)
      smooth: true
      asynchronous: false
      cache: false
    }
    WheelHandler {
      acceptedModifiers: Qt.ControlModifier
      onWheel: function (event) {
        var d = event.angleDelta.y
        if (d === 0) { return }
        viewport.zoomBy(d > 0 ? 0.1 : -0.1)
        event.accepted = true
      }
    }
  }
  Text {
    anchors.centerIn: parent
    width: parent.width - 48
    horizontalAlignment: Text.AlignHCenter
    visible: viewport.source.length === 0
    text: "포트를 추출하거나 폴더를 열면 여기에 4:3 블록도가 표시됩니다."
    color: "#64748B"
    font.pixelSize: 13
    wrapMode: Text.Wrap
  }
}
