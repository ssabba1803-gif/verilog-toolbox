import QtQuick

// 패널 왼쪽·위 경계와 왼쪽 위 모서리를 드래그해 크기를 바꾸는 손잡이 3종.
// resized(newWidth, newHeight)로 바꿀 크기를 알려 준다(오른쪽 아래는 고정).
Item {
  id: handles
  property Item target: null
  signal resized(real newWidth, real newHeight)

  property real pressX: 0
  property real pressY: 0
  property real pressW: 0
  property real pressH: 0

  function begin(mouse) {
    const p = handles.mapToItem(null, mouse.x, mouse.y)
    handles.pressX = p.x
    handles.pressY = p.y
    handles.pressW = handles.target ? handles.target.width : 0
    handles.pressH = handles.target ? handles.target.height : 0
  }
  function drag(mouse, useW, useH) {
    const p = handles.mapToItem(null, mouse.x, mouse.y)
    const w = useW ? handles.pressW + (handles.pressX - p.x) : handles.pressW
    const h = useH ? handles.pressH + (handles.pressY - p.y) : handles.pressH
    handles.resized(w, h)
  }

  // 왼쪽 경계: 가로 크기 조절
  Item {
    width: 10
    anchors.left: parent.left
    anchors.top: parent.top
    anchors.bottom: parent.bottom
    Rectangle {
      anchors.verticalCenter: parent.verticalCenter
      anchors.left: parent.left
      anchors.leftMargin: 2
      width: 4
      height: 46
      radius: 2
      color: leftArea.pressed || leftArea.containsMouse
             ? Theme.accent : "#3B3E56"
    }
    MouseArea {
      id: leftArea
      anchors.fill: parent
      hoverEnabled: true
      cursorShape: Qt.SplitHCursor
      onPressed: function (mouse) { handles.begin(mouse) }
      onPositionChanged: function (mouse) {
        if (pressed) { handles.drag(mouse, true, false) }
      }
    }
  }

  // 위 경계: 세로 크기 조절
  Item {
    height: 10
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.top: parent.top
    Rectangle {
      anchors.horizontalCenter: parent.horizontalCenter
      anchors.top: parent.top
      anchors.topMargin: 2
      width: 46
      height: 4
      radius: 2
      color: topArea.pressed || topArea.containsMouse ? Theme.accent : "#3B3E56"
    }
    MouseArea {
      id: topArea
      anchors.fill: parent
      hoverEnabled: true
      cursorShape: Qt.SplitVCursor
      onPressed: function (mouse) { handles.begin(mouse) }
      onPositionChanged: function (mouse) {
        if (pressed) { handles.drag(mouse, false, true) }
      }
    }
  }

  // 왼쪽 위 모서리: 가로·세로 동시에 조절
  Item {
    width: 18
    height: 18
    anchors.left: parent.left
    anchors.top: parent.top
    MouseArea {
      anchors.fill: parent
      hoverEnabled: true
      cursorShape: Qt.SizeFDiagCursor
      onPressed: function (mouse) { handles.begin(mouse) }
      onPositionChanged: function (mouse) {
        if (pressed) { handles.drag(mouse, true, true) }
      }
    }
  }
}
