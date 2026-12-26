import QtQuick
import QtQuick.Layouts

RowLayout {
  id: actions
  property bool ready: false
  signal headerRequested()
  signal specRequested()

  spacing: 8

  PillButton {
    text: "C 헤더 저장(.h)"
    enabled: actions.ready
    onClicked: actions.headerRequested()
  }
  PillButton {
    text: "사양서 저장"
    enabled: actions.ready
    onClicked: actions.specRequested()
  }
  Item { Layout.fillWidth: true }
}
