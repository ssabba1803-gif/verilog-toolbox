import QtQuick
import QtQuick.Window
// 왼쪽 고정 사이드바 — 다크 패널, 활성 도구는 피클 퍼플(#8B5CF6) 포인트.
Rectangle {
  id: sidebar
  property var tools: []
  property string currentId: ""
  signal toolSelected(string id)
  function loadOf(id) {
    return id === "hierarchy_extractor" ? hierExtractor.load
         : id === "signal_tracer" ? signalTracer.load : ({})
  }
  function iconOf(id, sel) {
    var m = { "port_extractor": "port_ext", "top_builder": "top_gen",
              "tb_generator": "tb_gen", "apb_reg_generator": "apb_reg",
              "apb_demux_gen": "apb_demux",
              "mem_wrapper": "mem_wrap",
              "hierarchy_extractor": "hier_tree",
              "signal_tracer": "signal_trace" }
    return "qrc:/qt/qml/ToolboxShell/resources/icons/" +
           (m[id] || "port_ext") + (sel ? "_on.svg" : "_off.svg")
  }
  color: Theme.sidebar; border.color: Theme.borderMid; border.width: 1
  Rectangle {
    x: 1; y: 1; width: parent.width - 2; height: 2; color: Theme.accentStrong
  }
  // 맨 위 빈 띠: 누른 채 움직이면 창 이동, 더블클릭이면 최대화/복원.
  MouseArea {
    id: dragArea
    anchors.left: parent.left; anchors.right: parent.right
    anchors.top: parent.top; height: 14
    property bool moving: false
    onPressed: dragArea.moving = false
    onPositionChanged: function (mouse) {
      if (pressed && !dragArea.moving) {
        dragArea.moving = true
        Window.window.startSystemMove()
      }
    }
    onDoubleClicked: {
      var w = Window.window
      if (w.visibility === Window.Maximized) { w.showNormal() }
      else { w.showMaximized() }
    }
  }
  Column {
    anchors.fill: parent
    anchors.topMargin: 14; anchors.bottomMargin: 10
    anchors.leftMargin: 10; anchors.rightMargin: 10
    spacing: 6
    Column {
      width: parent.width; spacing: 6
      Repeater {
        model: sidebar.tools
        delegate: SidebarItem {
          width: parent ? parent.width : 0
          title: modelData.title; subtitle: modelData.subtitle
          selected: modelData.id === sidebar.currentId
          iconSource: sidebar.iconOf(modelData.id,
                                     modelData.id === sidebar.currentId)
          canMoveUp: index > 0
          canMoveDown: index < sidebar.tools.length - 1
          load: sidebar.loadOf(modelData.id)
          onClicked: sidebar.toolSelected(modelData.id)
          onMoveUp: toolRegistry.moveUp(index)
          onMoveDown: toolRegistry.moveDown(index)
        }
      }
    }
    Item { width: 1; height: 2 }
    Item {
      width: parent.width; height: 26
      visible: toolRegistry.customOrder === true
      Rectangle {
        anchors.fill: parent; radius: Theme.radiusChip
        color: resetArea.containsMouse ? "#22FFFFFF" : "transparent"
        border.width: 1; border.color: "#22FFFFFF"
      }
      Text {
        anchors.centerIn: parent; text: "↺ 사이드바 순서 초기화"
        color: Theme.textDim; font.pixelSize: 11
      }
      MouseArea {
        id: resetArea
        anchors.fill: parent; hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: toolRegistry.resetOrder()
      }
    }
  }
}
