import QtQuick
import QtQuick.Layouts
// 폴더 일괄 추출 미리보기 한 줄. Top 매칭 여부·출력 파일명을 함께 보여 준다.
Rectangle {
  id: row
  property var entry: ({})
  property bool recognized: entry.recognized === true
  property bool checked: entry.checked === true
  property bool isTop: entry.topRole === "top"
  signal toggled(bool checked)
  implicitHeight: 42; radius: 10
  color: recognized ? (checked ? "#33A50034" : "#12FFFFFF") : "#08FFFFFF"
  border.width: 1
  border.color: recognized
                ? (checked ? "#99A50034" : "#30FFFFFF") : "#18FFFFFF"
  opacity: recognized && !isTop ? 1.0 : 0.55
  Rectangle {
    anchors.left: parent.left; anchors.leftMargin: 12
    anchors.verticalCenter: parent.verticalCenter
    width: 20; height: 20; radius: 5
    color: row.checked ? Theme.accentStrong : "transparent"
    border.width: 1; border.color: row.recognized ? "#80FFFFFF" : "#30FFFFFF"
    Text {
      anchors.centerIn: parent; visible: row.checked
      text: "✔"; color: Theme.accentDark; font.pixelSize: 12
    }
  }
  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 42; anchors.rightMargin: 12; spacing: 10
    Text {
      text: row.entry.relPath || ""
      color: row.recognized ? Theme.textMain : Theme.textDim
      font.pixelSize: 13
      font.bold: row.recognized
      elide: Text.ElideMiddle
      Layout.fillWidth: true
    }
    Rectangle {
      visible: row.recognized
      Layout.preferredWidth: 150
      Layout.preferredHeight: 22
      radius: 11
      color: row.isTop ? "#22FFFFFF" : "#33A50034"
      border.color: row.isTop ? "#40FFFFFF" : "#80A50034"
      border.width: 1
      Text {
        anchors.centerIn: parent
        text: row.entry.topBadge
              || ("✔ " + (row.entry.ext || ".v") + " 인식")
        color: row.isTop ? Theme.textDim : Theme.accent
        font.pixelSize: 11
      }
    }
    Text {
      visible: row.recognized && (row.entry.outputNames || "").length > 0
      text: "→ " + (row.entry.outputNames || "")
      color: Theme.textBody
      font.pixelSize: 11
      elide: Text.ElideRight
      Layout.maximumWidth: 230
    }
    Text {
      visible: !row.recognized
      text: row.entry.reason || "제외"
      color: Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideRight
      Layout.maximumWidth: 180
    }
    Text {
      text: row.entry.statusText || ""
      color: row.entry.status === "fail" ? Theme.danger
           : (row.entry.status === "warn" ? Theme.warn : Theme.textDim)
      font.pixelSize: 11
      elide: Text.ElideRight
      horizontalAlignment: Text.AlignRight
      Layout.maximumWidth: 220
    }
  }
  MouseArea {
    anchors.fill: parent; enabled: row.recognized && !row.isTop
    cursorShape: Qt.PointingHandCursor
    onClicked: row.toggled(!row.checked)
  }
}
