import QtQuick

Rectangle {
  id: sw
  property bool checked: false
  signal toggled(bool value)

  width: 40
  height: 22
  radius: 11
  color: checked ? Theme.accentStrong : "#26FFFFFF"

  Rectangle {
    width: 16
    height: 16
    radius: 8
    y: 3
    x: sw.checked ? sw.width - width - 3 : 3
    color: sw.checked ? Theme.accentDark : Theme.textMain
    Behavior on x { NumberAnimation { duration: 120 } }
  }
  MouseArea {
    anchors.fill: parent
    cursorShape: Qt.PointingHandCursor
    onClicked: sw.toggled(!sw.checked)
  }
}
