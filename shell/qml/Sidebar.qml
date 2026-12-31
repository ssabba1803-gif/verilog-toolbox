import QtQuick
// 왼쪽 고정 사이드바 — 다크 패널, 활성 도구는 피클 퍼플(#8B5CF6) 포인트.
Rectangle {
  id: sidebar
  property var tools: []
  property string currentId: ""
  signal toolSelected(string id)
  // Signal Tracer는 Hier Tree 아래 화면이라 Hier Tree 메뉴를 활성으로 둔다.
  function isActive(id) {
    if (id === sidebar.currentId) { return true }
    if (id !== "hierarchy_extractor") { return false }
    return sidebar.currentId === "signal_tracer"
  }
  function loadOf(id) {
    return id === "hierarchy_extractor" ? hierExtractor.load
         : id === "signal_tracer" ? signalTracer.load : ({})
  }
  function iconOf(id, sel) {
    var m = { "port_extractor": "port_ext", "top_builder": "top_gen",
              "tb_generator": "tb_gen", "stub_gen": "stub_gen",
              "hierarchy_extractor": "hier_tree",
              "signal_tracer": "signal_trace" }
    return "qrc:/qt/qml/ToolboxShell/resources/icons/" +
           (m[id] || "port_ext") + (sel ? "_on.svg" : "_off.svg")
  }
  color: Theme.sidebar; border.color: Theme.borderMid; border.width: 1
  Rectangle {
    x: 1; y: 1; width: parent.width - 2; height: 2; color: Theme.accentStrong
  }
  Column {
    anchors.fill: parent
    anchors.topMargin: 10; anchors.bottomMargin: 10
    anchors.leftMargin: 10; anchors.rightMargin: 10
    spacing: 6
    Column {
      width: parent.width; spacing: 6
      Repeater {
        model: sidebar.tools
        delegate: SidebarItem {
          width: parent ? parent.width : 0
          title: modelData.title
          selected: sidebar.isActive(modelData.id)
          iconSource: sidebar.iconOf(modelData.id,
                                     sidebar.isActive(modelData.id))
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
