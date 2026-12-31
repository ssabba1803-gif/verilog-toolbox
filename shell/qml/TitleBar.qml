import QtQuick
import QtQuick.Window

// 맨 윗줄 타이틀 바. 본문보다 살짝 밝은 배경과 1px 하단 경계선으로 창 경계를
// 드러내고, 빈 곳을 잡아 끌면 창 이동, 더블클릭이면 최대화/복원.
// Windows에서는 Win32 WM_NCHITTEST가 이 띠에 HTCAPTION을 돌려주고 창 버튼에는
// HTCLIENT를 돌려줘 네이티브 이동·에어로 스냅·더블클릭이 그대로 동작한다.
// 다른 OS에서는 아래 드래그 MouseArea가 startSystemMove로 같은 일을 한다.
Rectangle {
  id: bar
  objectName: "vtCaptionBar"
  property bool maximized: false
  signal minimizeRequested()
  signal toggleMaximizeRequested()
  signal closeRequested()

  height: 32
  color: Theme.titleBar

  // 경계면을 살짝 구분하는 하단 1px 선.
  Rectangle {
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.bottom: parent.bottom
    height: 1
    color: Theme.titleBarBorder
  }
  Text {
    anchors.left: parent.left
    anchors.leftMargin: 14
    anchors.verticalCenter: parent.verticalCenter
    text: "Verilog Toolbox"
    color: Theme.textDim
    font.pixelSize: 12
  }
  // 비Windows용 이동·더블클릭 띠(Windows는 HTCAPTION이 가로챈다).
  MouseArea {
    id: dragArea
    objectName: "vtCaptionDrag"
    anchors.fill: parent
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
  WindowControls {
    anchors.right: parent.right
    anchors.top: parent.top
    anchors.bottom: parent.bottom
    maximized: bar.maximized
    onMinimizeRequested: bar.minimizeRequested()
    onToggleMaximizeRequested: bar.toggleMaximizeRequested()
    onCloseRequested: bar.closeRequested()
  }
}
