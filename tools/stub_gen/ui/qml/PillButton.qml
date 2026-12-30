import QtQuick
import QtQuick.Controls

Rectangle {
  id: btn
  property string text: ""
  property bool primary: false
  property bool highlight: false
  property string iconSource: ""
  property string tip: ""
  readonly property bool hovered: area.containsMouse && btn.enabled
  signal clicked()

  implicitHeight: btn.text.length === 0 ? 30 : 38
  implicitWidth: btn.text.length === 0 ? 32 : row.implicitWidth + 34
  radius: Theme.radiusButton
  color: !btn.enabled ? "#14FFFFFF"
      : (btn.primary
         ? (area.pressed ? Theme.accentPressed
            : (btn.hovered ? Theme.accentHover : Theme.accentStrong))
         : (btn.hovered ? "#20FFFFFF" : "#14FFFFFF"))
  border.width: btn.primary ? 0 : 1
  border.color: btn.primary ? "transparent"
      : (btn.highlight ? Theme.accent
         : (btn.hovered ? "#455066" : "#2A2D3D"))
  opacity: btn.enabled ? 1.0 : 0.45
  Behavior on color { ColorAnimation { duration: 90 } }

  ToolTip.visible: btn.tip.length > 0 && area.containsMouse
  ToolTip.delay: 450
  ToolTip.text: btn.tip

  Row {
    id: row
    anchors.centerIn: parent
    spacing: 6
    Image {
      visible: btn.iconSource.length > 0
      width: 15
      height: 15
      anchors.verticalCenter: parent.verticalCenter
      source: btn.iconSource
      sourceSize.width: 30
      sourceSize.height: 30
      fillMode: Image.PreserveAspectFit
      smooth: true
    }
    Text {
      anchors.verticalCenter: parent.verticalCenter
      text: btn.text
      color: btn.primary ? Theme.accentDark
          : (btn.highlight ? Theme.accent : Theme.textMain)
      font.pixelSize: 13
      font.bold: btn.primary
    }
  }
  MouseArea {
    id: area
    anchors.fill: parent
    enabled: btn.enabled
    hoverEnabled: true
    cursorShape: Qt.PointingHandCursor
    onClicked: btn.clicked()
  }
}
