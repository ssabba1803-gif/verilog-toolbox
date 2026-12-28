import QtQuick

// 다른 도구를 보는 중에도 뜨는 비차단 완료 토스트(클릭 → 해당 도구로 이동).
Rectangle {
  id: host
  property string text: ""
  property string toolId: ""
  property string currentTool: ""  // 지금 보고 있는 도구면 토스트를 숨긴다
  signal jumpRequested(string id)

  visible: text.length > 0 && toolId !== currentTool
  width: label.implicitWidth + 52
  height: 44
  radius: 12
  color: "#F2140E12"
  border.width: 1
  border.color: Theme.accent
  z: 300

  function notifyLoad(id, title, load) {
    if (load.state === "loading") {
      text = ""
      toolId = ""
      return
    }
    if (load.state !== "done") { return }
    text = title + " 로드 완료 · " + (load.modules || 0) + "개 모듈 · "
           + (load.elapsed || "0.0s")
    toolId = id
    timer.restart()
  }

  Connections {
    target: hierExtractor
    function onLoadChanged() {
      host.notifyLoad("hierarchy_extractor", "Hierarchy", hierExtractor.load)
    }
  }
  Connections {
    target: signalTracer
    function onLoadChanged() {
      host.notifyLoad("signal_tracer", "Signal", signalTracer.load)
    }
  }
  Rectangle {
    anchors.left: parent.left
    anchors.leftMargin: 1
    anchors.verticalCenter: parent.verticalCenter
    width: 4
    height: 24
    radius: 2
    color: Theme.accentStrong
  }
  Text {
    id: label
    anchors.centerIn: parent
    text: host.text
    color: Theme.textMain
    font.pixelSize: 12
    font.bold: true
  }
  MouseArea {
    anchors.fill: parent
    cursorShape: Qt.PointingHandCursor
    onClicked: {
      host.jumpRequested(host.toolId)
      host.text = ""
    }
  }
  Timer {
    id: timer
    interval: 8000
    onTriggered: host.text = ""
  }
}
