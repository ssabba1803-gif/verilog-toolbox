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
    iconSource: "icons/image.svg"
    tip: "연결 블록도 SVG 저장"
    enabled: actions.ready
    onClicked: actions.svgRequested()
  }
  PillButton {
    text: "스텁 .v"
    iconSource: "icons/file.svg"
    tip: "서브모듈 블랙박스 스텁 .v 저장"
    enabled: actions.ready
    onClicked: actions.stubRequested()
  }
  PillButton {
    text: "제약 초안"
    iconSource: "icons/doc.svg"
    tip: "SDC/XDC 제약 초안 저장"
    enabled: actions.ready
    onClicked: actions.constraintRequested()
  }
  Item { Layout.fillWidth: true }
}
