import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 연결된 모듈 목록(컴팩트). 클릭하면 연결도에서 그 모듈을 강조(토글).
ColumnLayout {
  id: panel
  property var ui: topBuilder.ui
  readonly property var mods: panel.ui.diagramModules || []
  spacing: 4

  RowLayout {
    Layout.fillWidth: true
    spacing: 6
    Text {
      text: "연결된 모듈"
      color: Theme.textMain
      font.pixelSize: 13
      font.bold: true
    }
    Text {
      text: panel.mods.length
      color: Theme.accent
      font.pixelSize: 12
      font.bold: true
    }
    Item { Layout.fillWidth: true }
    Text {
      text: "클릭 → 연결도 강조"
      color: Theme.textDim
      font.pixelSize: 10
    }
  }
  Rectangle { Layout.fillWidth: true; height: 1; color: Theme.borderMid }

  ListView {
    Layout.fillWidth: true
    Layout.fillHeight: true
    visible: panel.mods.length > 0
    clip: true
    spacing: 3
    model: panel.mods
    delegate: ConnectedModuleRow {}
    ScrollBar.vertical: ScrollBar {
      policy: ScrollBar.AsNeeded
      width: 8
      contentItem: Rectangle {
        implicitWidth: 5
        radius: 3
        color: Theme.borderTop
      }
      background: Rectangle { implicitWidth: 8; color: "transparent" }
    }
  }
  Text {
    visible: panel.mods.length === 0
    Layout.fillWidth: true
    Layout.fillHeight: true
    horizontalAlignment: Text.AlignHCenter
    verticalAlignment: Text.AlignVCenter
    wrapMode: Text.WordWrap
    color: Theme.textDim
    font.pixelSize: 12
    text: "de / PSEL 신호로 연결된 모듈이 없습니다."
  }
  Text {
    visible: (panel.ui.diagramUnconn || 0) > 0
    Layout.fillWidth: true
    elide: Text.ElideRight
    color: Theme.warn
    font.pixelSize: 10
    text: "미연결 " + (panel.ui.diagramUnconn || 0)
          + "건 — NC·상수이거나 한쪽만 연결된 매칭 신호"
  }
}
