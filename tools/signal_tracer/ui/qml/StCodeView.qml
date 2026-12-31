import QtQuick
import QtQuick.Controls

// 원문 코드 뷰: 줄 번호(고정) + 신호 토큰(클릭 추적), 가상화로 큰 파일도 가볍다.
// 세로는 ListView 스크롤, 가로는 가로 스크롤바·Shift+휠·트랙패드로 옮긴다.
Rectangle {
  id: view
  objectName: "stCodeView"
  property var lines: []
  property real hOffset: 0
  property real lineWidth: 0
  property bool syncing: false

  radius: 8
  color: "#0AFFFFFF"
  border.width: 1
  border.color: "#22FFFFFF"
  clip: true

  onLinesChanged: { view.hOffset = 0; view.measure() }
  onHOffsetChanged: view.syncBar()
  onLineWidthChanged: view.syncBar()

  function maxHOffset() { return Math.max(0, view.lineWidth - codeList.width) }
  function scrollBy(dx) {
    view.hOffset = Math.max(0, Math.min(view.maxHOffset(), view.hOffset + dx))
  }
  function syncBar() {
    if (hbar.pressed) { return }
    const range = view.maxHOffset()
    syncing = true
    hbar.position = (range > 0 && view.lineWidth > 0)
                    ? Math.min(1 - hbar.size, view.hOffset / view.lineWidth) : 0
    syncing = false
  }
  function measure() {
    let widest = 0
    for (let i = 0; i < view.lines.length; ++i) {
      const segs = view.lines[i].segs || []
      let cols = 0
      for (let j = 0; j < segs.length; ++j) {
        const t = segs[j].t || ""
        for (let k = 0; k < t.length; ++k) {
          cols += t.charCodeAt(k) > 0x2000 ? 2 : 1
        }
      }
      if (cols > widest) { widest = cols }
    }
    const charW = metrics.advanceWidth > 0 ? metrics.advanceWidth / 10 : 8
    view.lineWidth = 48 + Math.ceil(widest * charW) + 24
  }

  TextMetrics {
    id: metrics
    font.family: Theme.mono
    font.pixelSize: 13
    text: "0000000000"
  }

  ListView {
    id: codeList
    objectName: "stCodeList"
    anchors.fill: parent
    anchors.margins: 6
    anchors.bottomMargin: view.maxHOffset() > 0 ? 16 : 6
    clip: true
    spacing: 0
    boundsBehavior: Flickable.StopAtBounds
    model: view.lines
    ScrollBar.vertical: ScrollBar {
      policy: codeList.contentHeight > codeList.height
              ? ScrollBar.AlwaysOn : ScrollBar.AlwaysOff
    }
    onWidthChanged: view.syncBar()
    delegate: Rectangle {
      width: Math.max(codeList.width, 48 + codeRow.implicitWidth + 16)
      height: 22
      color: index % 2 === 0 ? "#08FFFFFF" : "transparent"
      Text {
        x: 4
        width: 34
        height: 22
        horizontalAlignment: Text.AlignRight
        verticalAlignment: Text.AlignVCenter
        text: modelData.n
        color: "#5B6470"
        font.family: Theme.mono
        font.pixelSize: 12
      }
      Row {
        id: codeRow
        x: 48 - view.hOffset
        height: 22
        Repeater {
          model: modelData.segs
          delegate: StCodeToken {
            segText: modelData.t || ""
            signalName: modelData.s || ""
            onPicked: function (name) { signalTracer.pickSignal(name) }
          }
        }
      }
    }
  }

  // 가로 스크롤바: 코드가 화면보다 길 때만 보이고, 끌어서 옮긴다.
  ScrollBar {
    id: hbar
    objectName: "stCodeHbar"
    orientation: Qt.Horizontal
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.bottom: parent.bottom
    anchors.leftMargin: 8
    anchors.rightMargin: 8
    anchors.bottomMargin: 4
    policy: view.maxHOffset() > 0 ? ScrollBar.AlwaysOn : ScrollBar.AlwaysOff
    size: view.lineWidth > 0
          ? Math.max(0.05, Math.min(1, codeList.width / view.lineWidth)) : 1
    onPositionChanged: {
      if (syncing || !pressed || view.lineWidth <= 0) { return }
      view.hOffset = Math.max(0, Math.min(view.maxHOffset(),
                                          position * view.lineWidth))
    }
    onPressedChanged: if (!pressed) { view.syncBar() }
  }

  // Shift+휠: 가로 이동
  WheelHandler {
    acceptedModifiers: Qt.ShiftModifier
    onWheel: function (event) {
      const dy = event.angleDelta.y
      const d = dy !== 0 ? dy : event.angleDelta.x
      if (d === 0) { return }
      view.scrollBy(d > 0 ? -80 : 80)
      event.accepted = true
    }
  }
  // 트랙패드 가로 두 손가락 스크롤
  WheelHandler {
    onWheel: function (event) {
      if (Math.abs(event.angleDelta.x) <= Math.abs(event.angleDelta.y)) {
        event.accepted = false
        return
      }
      view.scrollBy(event.angleDelta.x > 0 ? -80 : 80)
      event.accepted = true
    }
  }
}
