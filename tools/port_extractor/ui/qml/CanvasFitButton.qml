import QtQuick
import QtQuick.Controls

// 흰 캔버스 모서리의 화면 맞춤(Fit) 아이콘 버튼.
Rectangle {
  id: btn
  property string tip: "화면 맞춤 (Fit)"
  signal clicked()

  width: 34
  height: 34
  radius: Theme.radiusChip
  color: area.containsMouse ? "#EDE9FE" : "#F8FAFC"
  border.width: 1
  border.color: area.containsMouse ? Theme.accentStrong : "#CBD5E1"
  Behavior on color { ColorAnimation { duration: 90 } }

  ToolTip.visible: area.containsMouse
  ToolTip.delay: 350
  ToolTip.text: btn.tip

  Image {
    anchors.centerIn: parent
    width: 17
    height: 17
    source: "icons/fit.svg"
    sourceSize.width: 34
    sourceSize.height: 34
    smooth: true
  }
  MouseArea {
    id: area
    anchors.fill: parent
    hoverEnabled: true
    cursorShape: Qt.PointingHandCursor
    onClicked: btn.clicked()
  }
}
