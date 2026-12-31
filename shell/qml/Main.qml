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
  property bool nativeMaximized: false
  property bool isMaximized: visibility === Window.Maximized
                             || nativeMaximized
  Connections {
    target: winFrame
    function onMaximizedChanged(maximized) {
      win.nativeMaximized = maximized
    }
  }
  property var tools: toolRegistry.tools
  property var sidebarTools: toolRegistry.sidebarTools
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
  function openTool(id) { win.currentId = id }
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
  // 맨 윗줄: 살짝 다른 색의 타이틀 바(드래그 이동·더블클릭 최대화·창 버튼).
  TitleBar {
    id: titleBar
    anchors.left: parent.left; anchors.right: parent.right
    anchors.top: parent.top
    maximized: win.isMaximized
    onMinimizeRequested: win.showMinimized()
    onToggleMaximizeRequested: win.toggleMaximize()
    onCloseRequested: win.close()
  }
  Sidebar {
    id: sidebar
    visible: !popupMode
    anchors.top: titleBar.bottom; anchors.bottom: parent.bottom
    anchors.left: parent.left
    width: 224
    tools: win.sidebarTools
    currentId: win.currentId
    onToolSelected: function (id) { win.currentId = id }
  }
  ToolHost {
    anchors.top: titleBar.bottom; anchors.bottom: parent.bottom
    anchors.left: popupMode ? parent.left : sidebar.right
    anchors.right: parent.right
    tools: win.tools
    currentId: win.currentId
    autoLoadTool: popupMode ? popupToolId : ""
    autoLoadPath: popupMode ? popupPath : ""
    onNavigateRequested: function (id) { win.openTool(id) }
  }
  LoadToast {
    anchors.horizontalCenter: parent.horizontalCenter
    anchors.bottom: parent.bottom; anchors.bottomMargin: 74
    currentTool: win.currentId
    onJumpRequested: function (id) { win.currentId = id }
  }
  // Windows는 네이티브 WM_NCHITTEST가 8방향 리사이즈를 맡는다.
  ResizeEdges {
    anchors.fill: parent
    z: 600
    disabled: win.isMaximized || Qt.platform.os === "windows"
    topGap: 0
  }
}
