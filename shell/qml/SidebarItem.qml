import QtQuick

Rectangle {
  id: item
  property string title: ""
  property string subtitle: ""
  property string iconSource: ""
  property bool selected: false
  property bool canMoveUp: false
  property bool canMoveDown: false
  property var load: ({})
  signal clicked()
  signal moveUp()
  signal moveDown()

  implicitHeight: 46; radius: Theme.radiusButton
  color: selected ? Theme.accentTint
                  : (hover.hovered ? "#14FFFFFF" : "transparent")
  border.color: selected ? "#998B5CF6" : "transparent"; border.width: 1

  HoverHandler { id: hover }

  Rectangle {
    visible: item.selected
    anchors.left: parent.left; anchors.verticalCenter: parent.verticalCenter
    width: 3; height: 24; radius: 2; color: Theme.accentStrong
  }
  Image {
    id: icon
    anchors.left: parent.left
    anchors.leftMargin: 14
    anchors.verticalCenter: parent.verticalCenter
    width: 18
    height: 18
    source: item.iconSource
    sourceSize.width: 36
    sourceSize.height: 36
    smooth: true
    fillMode: Image.PreserveAspectFit
  }
  Text {
    anchors.left: icon.right
    anchors.leftMargin: 10
    anchors.right: parent.right
    anchors.rightMargin: (hover.hovered || item.load.active) ? 66 : 12
    anchors.verticalCenter: parent.verticalCenter
    text: item.title
    elide: Text.ElideRight
    fontSizeMode: Text.HorizontalFit
    minimumPixelSize: 10
    color: item.selected ? Theme.accent : Theme.textMain
    font.pixelSize: 15
    font.bold: true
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
