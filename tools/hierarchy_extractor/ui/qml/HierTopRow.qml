import QtQuick

// 탑 후보 팝업의 한 줄: 모듈명 (하위 N). 클릭하면 그 후보를 고른다.
Rectangle {
  id: row
  property var item: ({})
  property bool selected: false
  signal chosen()

  height: 28
  radius: 6
  color: row.selected ? "#33E03E63"
                      : (mouse.containsMouse ? "#14FFFFFF" : "transparent")
  Text {
    anchors.left: parent.left
    anchors.leftMargin: 8
    anchors.right: parent.right
    anchors.rightMargin: 8
    anchors.verticalCenter: parent.verticalCenter
    text: (row.item.name || "") + " (하위 " + (row.item.instances || 0) + ")"
    color: Theme.textMain
    font.pixelSize: 12
    elide: Text.ElideRight
  }
  MouseArea {
    id: mouse
    anchors.fill: parent
    hoverEnabled: true
    cursorShape: Qt.PointingHandCursor
    onClicked: row.chosen()
  }
}
