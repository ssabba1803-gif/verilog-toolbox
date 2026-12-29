import QtQuick
import QtQuick.Controls

// 흰 캔버스 모서리에 떠 있는 PPT 복사 아이콘 버튼(겹친 둥근 사각형).
Rectangle {
  id: btn
  property string tip: "PPT 복사"
  property bool done: false
  signal clicked()

  width: 34
  height: 34
  radius: Theme.radiusChip
  color: area.containsMouse ? "#EDE9FE" : "#F8FAFC"
  border.width: 1
  border.color: btn.done ? "#34D399"
      : (area.containsMouse ? Theme.accentStrong : "#CBD5E1")
  opacity: btn.enabled ? 1.0 : 0.4
  Behavior on color { ColorAnimation { duration: 90 } }

  ToolTip.visible: area.containsMouse
  ToolTip.delay: 350
  ToolTip.text: btn.tip

  Image {
    anchors.centerIn: parent
    width: 17
    height: 17
    source: btn.done ? "icons/check_green.svg" : "icons/copy_dark.svg"
    sourceSize.width: 34
    sourceSize.height: 34
    fillMode: Image.PreserveAspectFit
    smooth: true
  }
  MouseArea {
    id: area
    anchors.fill: parent
    hoverEnabled: true
    enabled: btn.enabled
    cursorShape: Qt.PointingHandCursor
    onClicked: {
      btn.done = true
      btn.clicked()
      resetTimer.restart()
    }
  }
  Timer {
    id: resetTimer
    interval: 1300
    onTriggered: btn.done = false
  }
}
