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
    iconSource: "icons/save.svg"
    tip: "레지스터 C 헤더(.h) 저장"
    enabled: actions.ready
    onClicked: actions.headerRequested()
  }
  PillButton {
    text: "사양서 저장"
    iconSource: "icons/doc.svg"
    tip: "레지스터 사양서(.html/.md) 저장"
    enabled: actions.ready
    onClicked: actions.specRequested()
  }
  Item { Layout.fillWidth: true }
}
