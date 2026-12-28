import QtQuick
import QtQuick.Layouts

// 폴더 일괄 추출 미리보기 목록 한 줄. 인식된 .v/.sv는 LG 레드 강조 + 체크박스.
Rectangle {
  id: row
  property var entry: ({})
  property bool recognized: entry.recognized === true
  property bool checked: entry.checked === true
  signal toggled(bool checked)

  implicitHeight: 42
  radius: 10
  color: recognized ? (checked ? "#33A50034" : "#12FFFFFF") : "#08FFFFFF"
  border.width: 1
  border.color: recognized
                ? (checked ? "#99A50034" : "#30FFFFFF") : "#18FFFFFF"
  opacity: recognized ? 1.0 : 0.45

  Rectangle {
    anchors.left: parent.left
    anchors.leftMargin: 12
    anchors.verticalCenter: parent.verticalCenter
    width: 20
    height: 20
    radius: 5
    color: row.checked ? Theme.accentStrong : "transparent"
    border.width: 1
    border.color: row.recognized ? "#80FFFFFF" : "#30FFFFFF"
    Text {
      anchors.centerIn: parent
      visible: row.checked
      text: "✔"
      color: Theme.accentDark
      font.pixelSize: 12
    }
  }
  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 42
    anchors.rightMargin: 12
    spacing: 10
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
      Layout.preferredWidth: 96
      Layout.preferredHeight: 22
      radius: 11
      color: "#33A50034"
      border.color: "#80A50034"
      border.width: 1
      Text {
        anchors.centerIn: parent
        text: "✔ " + (row.entry.ext || ".v") + " 인식"
        color: Theme.accent
        font.pixelSize: 11
      }
    }
    Text {
      visible: !row.recognized
      text: row.entry.reason || "제외"
      color: Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideRight
      Layout.maximumWidth: 200
    }
    Text {
      text: row.entry.statusText || ""
      color: row.entry.status === "fail" ? Theme.danger
           : (row.entry.status === "warn" ? Theme.warn : Theme.textDim)
      font.pixelSize: 11
      elide: Text.ElideRight
      horizontalAlignment: Text.AlignRight
      Layout.maximumWidth: 280
    }
  }
  MouseArea {
    anchors.fill: parent
    enabled: row.recognized
    cursorShape: Qt.PointingHandCursor
    onClicked: row.toggled(!row.checked)
  }
}
