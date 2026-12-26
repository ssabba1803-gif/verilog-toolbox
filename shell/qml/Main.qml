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
  property int currentIndex: 0

  Rectangle { anchors.fill: parent; color: Theme.bg }
  Rectangle {
    x: -180; y: -240; width: 620; height: 620; radius: 310
    color: "#16161B"
  }

  // 왼쪽 고정 사이드바 — 다크 글래스 패널, 활성 도구는 #BFFF4A 포인트.
  Rectangle {
    id: sidebar
    anchors.top: parent.top
    anchors.bottom: parent.bottom
    anchors.left: parent.left
    width: 248
    color: Theme.sidebar
    border.color: Theme.borderMid
    border.width: 1

    Rectangle {
      x: 1; y: 1; width: parent.width - 2; height: 2; color: Theme.accent
    }

    Column {
      anchors.fill: parent
      anchors.margins: 16
      spacing: 10
      Row {
        spacing: 10
        Rectangle {
          y: 5; width: 10; height: 10; radius: 5
          color: Theme.accent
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
          model: win.tools
          delegate: SidebarItem {
            width: parent ? parent.width : 0
            title: modelData.title
            subtitle: modelData.subtitle
            selected: index === win.currentIndex
            onClicked: win.currentIndex = index
          }
        }
      }
      Item { width: 1; height: 8 }
      Text {
        text: "v" + toolboxMeta.version + " · 오프라인 · Qt 6"
        color: Theme.textDim
        font.pixelSize: 11
      }
    }
  }

  ToolHost {
    anchors.top: parent.top
    anchors.bottom: parent.bottom
    anchors.left: sidebar.right
    anchors.right: parent.right
    tools: win.tools
    currentIndex: win.currentIndex
  }
}
