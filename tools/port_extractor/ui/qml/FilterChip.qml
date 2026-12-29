import QtQuick
import QtQuick.Controls

// 요약·방향 필터 칩(활성 = 퍼플 선택 상태).
// 상태 칩은 VSC 스타일 선형 SVG 아이콘, 방향 칩은 색 글자로 구분한다.
Rectangle {
  id: chip
  property string label: ""
  property int count: -1
  property color dotColor: "transparent"
  property color labelColor: Theme.textBody
  property string iconSource: ""
  property bool active: false
  property string tip: ""
  signal clicked()

  implicitWidth: row.implicitWidth + 20
  implicitHeight: 26
  radius: Theme.radiusChip
  color: chip.active ? Theme.accentTint
      : (area.containsMouse ? Theme.panelHover : "#14FFFFFF")
  border.width: 1
  border.color: chip.active ? Theme.accentStrong : Theme.borderSoft

  ToolTip.visible: chip.tip.length > 0 && area.containsMouse
  ToolTip.delay: 400
  ToolTip.text: chip.tip

  Row {
    id: row
    anchors.centerIn: parent
    spacing: 5
    Rectangle {
      visible: chip.dotColor !== "transparent"
      width: 7
      height: 7
      radius: 4
      color: chip.dotColor
      anchors.verticalCenter: parent.verticalCenter
    }
    Image {
      visible: chip.iconSource.length > 0
      width: 13
      height: 13
      source: chip.iconSource
      sourceSize.width: 26
      sourceSize.height: 26
      smooth: true
      anchors.verticalCenter: parent.verticalCenter
    }
    Text {
      text: chip.label
      color: chip.active ? Theme.accent : chip.labelColor
      font.pixelSize: 12
      font.bold: chip.active
      anchors.verticalCenter: parent.verticalCenter
    }
    Text {
      visible: chip.count >= 0
      text: chip.count
      color: chip.active ? Theme.accent : Theme.textDim
      font.pixelSize: 12
      anchors.verticalCenter: parent.verticalCenter
    }
  }
  MouseArea {
    id: area
    anchors.fill: parent
    hoverEnabled: true
    cursorShape: Qt.PointingHandCursor
    onClicked: chip.clicked()
  }
}
