import QtQuick
import QtQuick.Window

// 커스텀 다크 타이틀바 — OS 흰 타이틀바를 없애고 블랙 바 위에
// 흰색 최소화(—) · 최대화/복원(□) · 종료(×) 버튼만 둔다.
Rectangle {
  id: bar
  height: 36
  color: Theme.titleBar
  property bool maximized: false
  signal minimizeRequested()
  signal toggleMaximizeRequested()
  signal closeRequested()

  Rectangle {   // 얇은 하단 구분선
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.bottom: parent.bottom
    height: 1
    color: Theme.borderMid
  }

  Image {       // 왼쪽 앱 아이콘(제목 텍스트 없음)
    id: appIcon
    anchors.left: parent.left
    anchors.leftMargin: 12
    anchors.verticalCenter: parent.verticalCenter
    width: 18
    height: 18
    sourceSize: Qt.size(18, 18)
    source: "qrc:/qt/qml/ToolboxShell/resources/icon.png"
    smooth: true
  }

  // 빈 영역: 누른 채 움직이면 창 이동, 더블클릭이면 최대화/복원.
  MouseArea {
    id: dragArea
    anchors.left: appIcon.right
    anchors.leftMargin: 8
    anchors.right: buttons.left
    anchors.top: parent.top
    anchors.bottom: parent.bottom
    property bool moving: false
    onPressed: dragArea.moving = false
    onPositionChanged: function (mouse) {
      if (pressed && !dragArea.moving) {
        dragArea.moving = true
        Window.window.startSystemMove()
      }
    }
    onDoubleClicked: bar.toggleMaximizeRequested()
  }

  Row {
    id: buttons
    anchors.right: parent.right
    anchors.top: parent.top
    TitleBarButton {
      kind: "min"
      onClicked: bar.minimizeRequested()
    }
    TitleBarButton {
      kind: "max"
      maximized: bar.maximized
      onClicked: bar.toggleMaximizeRequested()
    }
    TitleBarButton {
      kind: "close"
      onClicked: bar.closeRequested()
    }
  }
}
