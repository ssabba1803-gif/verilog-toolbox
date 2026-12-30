import QtQuick
import QtQuick.Controls

// 상단 헤더용 모노라인 아이콘 버튼(어두운 배경).
Rectangle {
  id: btn
  property string iconSource: ""
  property string tip: ""
  signal clicked()

  width: 30
  height: 30
  radius: Theme.radiusChip
  color: area.containsMouse && btn.enabled ? "#20FFFFFF" : "#14FFFFFF"
  border.width: 1
  border.color: area.containsMouse && btn.enabled ? Theme.accentStrong
                                                  : "#2A2D3D"
  opacity: btn.enabled ? 1.0 : 0.4
  Behavior on color { ColorAnimation { duration: 90 } }

  ToolTip.visible: btn.tip.length > 0 && area.containsMouse
  ToolTip.delay: 350
  ToolTip.text: btn.tip

  Image {
    anchors.centerIn: parent
    width: 17
    height: 17
    source: btn.iconSource
    sourceSize.width: 34
    sourceSize.height: 34
    smooth: true
  }
  MouseArea {
    id: area
    anchors.fill: parent
    hoverEnabled: true
    enabled: btn.enabled
    cursorShape: Qt.PointingHandCursor
    onClicked: btn.clicked()
  }
}
