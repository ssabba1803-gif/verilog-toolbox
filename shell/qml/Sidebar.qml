import QtQuick

// 왼쪽 고정 사이드바 — 다크 글래스 패널, 활성 도구는 LG 레드(#A50034) 포인트.
// 도구 순서는 항목에 마우스를 올리면 나오는 ↑/↓ 버튼으로 바꾸며 자동 저장된다.
Rectangle {
  id: sidebar
  property var tools: []
  property string currentId: ""
  signal toolSelected(string id)
  function loadOf(id) {
    return id === "hierarchy_extractor" ? hierExtractor.load
         : id === "signal_tracer" ? signalTracer.load : ({})
  }
  color: Theme.sidebar
  border.color: Theme.borderMid
  border.width: 1
  Rectangle {
    x: 1; y: 1; width: parent.width - 2; height: 2
    color: Theme.accentStrong
  }
  Column {
    anchors.fill: parent
    anchors.margins: 16
    spacing: 10
    Row {
      spacing: 10
      Rectangle {
        y: 5; width: 10; height: 10; radius: 5
        color: Theme.accentStrong
      }
      Text {
        text: "VERILOG TOOLBOX"
        color: Theme.textMain
        font.pixelSize: 15
        font.bold: true
      }
    }
    Text {
      text: "오프라인 RTL 도구 모음"
      color: Theme.textDim
      font.pixelSize: 11
    }
    Column {
      width: parent.width
      spacing: 8
      Repeater {
        model: sidebar.tools
        delegate: SidebarItem {
          width: parent ? parent.width : 0
          title: modelData.title
          subtitle: modelData.subtitle
          selected: modelData.id === sidebar.currentId
          canMoveUp: index > 0
          canMoveDown: index < sidebar.tools.length - 1
          load: sidebar.loadOf(modelData.id)
          onClicked: sidebar.toolSelected(modelData.id)
          onMoveUp: toolRegistry.moveUp(index)
          onMoveDown: toolRegistry.moveDown(index)
        }
      }
    }
    Item {
      width: parent.width
      height: 26
      visible: toolRegistry.customOrder === true
      Rectangle {
        anchors.fill: parent
        radius: 8
        color: resetArea.containsMouse ? "#22FFFFFF" : "transparent"
        border.width: 1
        border.color: "#22FFFFFF"
      }
      Text {
        anchors.centerIn: parent
        text: "↺ 사이드바 순서 초기화"
        color: Theme.textDim
        font.pixelSize: 11
      }
      MouseArea {
        id: resetArea
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: toolRegistry.resetOrder()
      }
    }
    Item { width: 1; height: 2 }
    WorkspaceBar { width: parent.width }
  }
}
