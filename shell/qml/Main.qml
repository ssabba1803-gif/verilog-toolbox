import QtQuick
import QtQuick.Controls
import QtQuick.Window

ApplicationWindow {
  id: win
  width: popupMode ? 1180 : 1320
  height: popupMode ? 800 : 840
  minimumWidth: 1040
  minimumHeight: 640
  visible: true
  title: "Verilog Toolbox"
  color: Theme.bg
  flags: Qt.FramelessWindowHint | Qt.Window
  property bool isMaximized: visibility === Window.Maximized
  property var tools: toolRegistry.tools
  property string currentId: ""
  Shortcut {
    enabled: popupMode
    sequences: ["Escape"]
    onActivated: win.close()
  }
  function toggleMaximize() {
    if (win.visibility === Window.Maximized) { win.showNormal() }
    else { win.showMaximized() }
  }
  function hasTool(list, id) {
    for (var p = 0; p < list.length; ++p) {
      if (list[p].id === id) { return true }
    }
    return false
  }
  function ensureCurrent() {
    var list = toolRegistry.tools
    if (popupMode && hasTool(list, popupToolId)) {
      win.currentId = popupToolId
      return
    }
    if (popupMode) { return }
    for (var i = 0; i < list.length; ++i) {
      if (list[i].id === currentId) { return }
    }
    currentId = list.length > 0 ? list[0].id : ""
  }
  Component.onCompleted: ensureCurrent()
  Connections {
    target: toolRegistry
    function onToolsChanged() { win.ensureCurrent() }
  }
  Rectangle { anchors.fill: parent; color: Theme.bg }
  Sidebar {
    id: sidebar
    visible: !popupMode
    anchors.top: parent.top; anchors.bottom: parent.bottom
    anchors.left: parent.left
    width: 224
    tools: win.tools
    currentId: win.currentId
    onToolSelected: function (id) { win.currentId = id }
  }
  ToolHost {
    anchors.top: parent.top; anchors.bottom: parent.bottom
    anchors.left: popupMode ? parent.left : sidebar.right
    anchors.right: parent.right
    tools: win.tools
    currentId: win.currentId
    autoLoadTool: popupMode ? popupToolId : ""
    autoLoadPath: popupMode ? popupPath : ""
  }
  // 도구 헤더 위 여백(맨 위 10px)만 덮는 투명 이동 띠.
  MouseArea {
    id: topDrag
    anchors.left: popupMode ? parent.left : sidebar.right
    anchors.right: parent.right
    anchors.top: parent.top
    height: 10
    z: 100
    property bool moving: false
    onPressed: topDrag.moving = false
    onPositionChanged: function (mouse) {
      if (pressed && !topDrag.moving) {
        topDrag.moving = true
        Window.window.startSystemMove()
      }
    }
    onDoubleClicked: win.toggleMaximize()
  }
  WindowControls {
    anchors.top: parent.top
    anchors.right: parent.right
    z: 500
    maximized: win.isMaximized
    onMinimizeRequested: win.showMinimized()
    onToggleMaximizeRequested: win.toggleMaximize()
    onCloseRequested: win.close()
  }
  LoadToast {
    anchors.horizontalCenter: parent.horizontalCenter
    anchors.bottom: parent.bottom; anchors.bottomMargin: 74
    currentTool: win.currentId
    onJumpRequested: function (id) { win.currentId = id }
  }
  ResizeEdges {
    anchors.fill: parent
    z: 600
    disabled: win.isMaximized
    topGap: 0
  }
}
