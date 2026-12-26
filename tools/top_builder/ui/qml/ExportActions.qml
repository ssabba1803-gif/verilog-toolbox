import QtQuick
import QtQuick.Layouts

RowLayout {
  id: actions
  property bool ready: false
  signal svgRequested()
  signal stubRequested()
  signal constraintRequested()

  spacing: 8

  Text {
    text: "내보내기"
    color: Theme.textDim
    font.pixelSize: 11
  }
  PillButton {
    text: "블록도 .svg"
    enabled: actions.ready
    onClicked: actions.svgRequested()
  }
  PillButton {
    text: "스텁 .v"
    enabled: actions.ready
    onClicked: actions.stubRequested()
  }
  PillButton {
    text: "제약 초안"
    enabled: actions.ready
    onClicked: actions.constraintRequested()
  }
  Item { Layout.fillWidth: true }
}
