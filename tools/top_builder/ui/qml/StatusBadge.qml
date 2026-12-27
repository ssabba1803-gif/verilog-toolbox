import QtQuick
import QtQuick.Layouts

// 3단 배지/상태 한 줄. 긴 오류 문장은 줄바꿈해서 잘리지 않게 보여 준다.
RowLayout {
  id: badge
  property string kind: "warning"
  property string label: ""
  spacing: 6

  Text {
    Layout.alignment: Qt.AlignTop
    text: badge.icon()
    color: badge.tone()
    font.pixelSize: 14
  }
  Text {
    Layout.fillWidth: true
    text: badge.label
    color: badge.tone()
    font.pixelSize: 13
    wrapMode: Text.WordWrap
  }
  function icon() {
    if (badge.kind === "error") { return "⛔" }
    if (badge.kind === "ok") { return "✔" }
    return "▲"
  }
  function tone() {
    if (badge.kind === "error") { return Theme.danger }
    if (badge.kind === "ok") { return Theme.success }
    return Theme.warn
  }
}
