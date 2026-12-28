import QtQuick

Rectangle {
  id: item
  property string title: ""
  property string subtitle: ""
  property bool selected: false
  property bool canMoveUp: false
  property bool canMoveDown: false
  property var load: ({})
  signal clicked()
  signal moveUp()
  signal moveDown()

  implicitHeight: 58
  radius: 12
  color: selected ? Theme.accentTint
                  : (hover.hovered ? "#12FFFFFF" : "transparent")
  border.color: selected ? "#80E03E63" : "transparent"
  border.width: 1

  HoverHandler { id: hover }

  Rectangle {
    visible: item.selected
    anchors.left: parent.left
    anchors.verticalCenter: parent.verticalCenter
    width: 3
    height: 26
    radius: 2
    color: Theme.accentStrong
  }
  Column {
    anchors.left: parent.left
    anchors.leftMargin: 16
    anchors.right: parent.right
    anchors.rightMargin: (hover.hovered || item.load.active) ? 66 : 10
    anchors.verticalCenter: parent.verticalCenter
    spacing: 3
    Text {
      text: item.title
      width: parent.width
      elide: Text.ElideRight
      fontSizeMode: Text.HorizontalFit
      minimumPixelSize: 10
      color: item.selected ? Theme.accent : Theme.textMain
      font.pixelSize: 14
      font.bold: true
    }
    Text {
      text: item.subtitle
      width: parent.width
      elide: Text.ElideRight
      color: Theme.textDim
      font.pixelSize: 11
    }
  }
  MouseArea {
    anchors.fill: parent
    cursorShape: Qt.PointingHandCursor
    onClicked: item.clicked()
  }
  SidebarLoadBadge {
    visible: item.load.active === true
    load: item.load
    anchors.right: parent.right
    anchors.rightMargin: hover.hovered ? 66 : 12
    anchors.verticalCenter: parent.verticalCenter
  }
  // 호버 시에만 보이는 순서 이동 버튼(offscreen·Windows 모두 확실한 클릭 방식).
  Row {
    visible: hover.hovered
    anchors.right: parent.right
    anchors.rightMargin: 8
    anchors.verticalCenter: parent.verticalCenter
    spacing: 4
    MoveButton {
      glyph: "↑"
      tip: "위로 이동"
      active: item.canMoveUp
      onClicked: item.moveUp()
    }
    MoveButton {
      glyph: "↓"
      tip: "아래로 이동"
      active: item.canMoveDown
      onClicked: item.moveDown()
    }
  }
}
