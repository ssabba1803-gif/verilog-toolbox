import QtQuick

Rectangle {
  id: item
  property string title: ""
  property string subtitle: ""
  property bool selected: false
  signal clicked()

  implicitHeight: 58
  radius: 12
  color: selected ? Theme.accentTint
                  : (hover.containsMouse ? "#12FFFFFF" : "transparent")
  border.color: selected ? "#80E03E63" : "transparent"
  border.width: 1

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
    anchors.rightMargin: 10
    anchors.verticalCenter: parent.verticalCenter
    spacing: 3
    Text {
      text: item.title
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
    id: hover
    anchors.fill: parent
    hoverEnabled: true
    cursorShape: Qt.PointingHandCursor
    onClicked: item.clicked()
  }
}
