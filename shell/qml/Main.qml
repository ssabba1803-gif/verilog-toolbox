import QtQuick
import QtQuick.Controls

ApplicationWindow {
  id: win
  width: 1320
  height: 840
  minimumWidth: 1040
  minimumHeight: 640
  visible: true
  title: "Verilog Toolbox"
  color: Theme.bg
  property var tools: toolRegistry.tools
  property string currentId: ""

  function ensureCurrent() {
    var list = toolRegistry.tools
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
    anchors.top: parent.top
    anchors.bottom: parent.bottom
    anchors.left: parent.left
    width: 248
    tools: win.tools
    currentId: win.currentId
    onToolSelected: function (id) { win.currentId = id }
  }

  ToolHost {
    anchors.top: parent.top
    anchors.bottom: parent.bottom
    anchors.left: sidebar.right
    anchors.right: parent.right
    tools: win.tools
    currentId: win.currentId
  }
  LoadToast {
    anchors.horizontalCenter: parent.horizontalCenter
    anchors.bottom: parent.bottom
    anchors.bottomMargin: 74
    currentTool: win.currentId
    onJumpRequested: function (id) { win.currentId = id }
  }
}
