import QtQuick
import QtQuick.Layouts

// 규칙 미리보기 한 줄: 출력 포트 · 색 배지(직결/PREADY=1/0/상수) · 생성문.
Rectangle {
  id: row
  property var entry: modelData
  readonly property string kindKey: entry ? (entry.kindKey || "zero") : "zero"
  width: ListView.view ? ListView.view.width : 0
  height: 28
  radius: 8
  color: "#0AFFFFFF"

  function ruleColor(key) {
    if (key === "direct") { return Theme.ruleDirect }
    if (key === "pready") { return Theme.rulePready }
    if (key === "const") { return Theme.ruleConst }
    return Theme.ruleZero
  }

  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 10
    anchors.rightMargin: 10
    spacing: 10
    Text {
      text: row.entry ? row.entry.outName : ""
      color: Theme.textMain
      font.family: Theme.mono
      font.pixelSize: 12
      font.bold: true
      Layout.preferredWidth: 130
      elide: Text.ElideRight
    }
    Rectangle {
      implicitWidth: badgeText.implicitWidth + 16
      implicitHeight: 20
      radius: 10
      color: "#1AFFFFFF"
      border.width: 1
      border.color: row.ruleColor(row.kindKey)
      Text {
        id: badgeText
        anchors.centerIn: parent
        text: row.entry ? row.entry.badge : ""
        color: row.ruleColor(row.kindKey)
        font.pixelSize: 11
        font.bold: true
      }
    }
    Text {
      text: row.entry ? row.entry.assignText : ""
      color: Theme.textBody
      font.family: Theme.mono
      font.pixelSize: 12
      elide: Text.ElideRight
      Layout.fillWidth: true
    }
  }
}
