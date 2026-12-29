import QtQuick
import QtQuick.Layouts
// 폴더 일괄 추출 미리보기 한 줄. 클릭하면 오른쪽 미리보기가 바뀐다.
Rectangle {
  id: row
  property var entry: ({})
  property bool recognized: entry.recognized === true
  property bool checked: entry.checked === true
  property bool isTop: entry.topRole === "top"
  property bool selected: false
  signal toggled(bool checked)
  signal previewRequested()
  implicitHeight: 36; radius: 10
  color: row.selected && recognized ? "#268B5CF6"
       : (recognized ? (checked ? "#338B5CF6" : "#12FFFFFF") : "#08FFFFFF")
  border.width: row.selected && recognized ? 2 : 1
  border.color: row.selected && recognized ? "#FF8B5CF6"
              : (recognized ? (checked ? "#998B5CF6" : "#30FFFFFF")
                            : "#18FFFFFF")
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
    MouseArea {
      anchors.fill: parent; enabled: row.recognized && !row.isTop
      cursorShape: Qt.PointingHandCursor
      onClicked: row.toggled(!row.checked)
    }
  }
  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 42; anchors.rightMargin: 12; spacing: 10
    Text {
      text: row.entry.relPath || ""
      color: row.recognized ? Theme.textMain : Theme.textDim
      font.pixelSize: 13; font.bold: row.recognized
      elide: Text.ElideMiddle; Layout.fillWidth: true
    }
    Rectangle {
      visible: row.recognized
      Layout.preferredWidth: 132; Layout.preferredHeight: 22; radius: 11
      color: row.isTop ? "#22FFFFFF" : "#1F34D399"
      border.color: row.isTop ? "#40FFFFFF" : "#8034D399"; border.width: 1
      Text {
        anchors.centerIn: parent
        text: row.entry.topBadge
              || ("✔ " + (row.entry.ext || ".v") + " 인식")
        color: row.isTop ? Theme.textDim : Theme.success
        font.pixelSize: 11
      }
    }
    Text {
      visible: row.recognized && (row.entry.outputNames || "").length > 0
      text: "→ " + (row.entry.outputNames || "")
      color: Theme.textBody; font.pixelSize: 11
      elide: Text.ElideRight; Layout.maximumWidth: 150
    }
    Text {
      visible: !row.recognized
      text: row.entry.reason || "제외"
      color: Theme.textDim; font.pixelSize: 11
      elide: Text.ElideRight; Layout.maximumWidth: 170
    }
    Text {
      text: row.entry.statusText || ""
      color: row.entry.status === "fail" ? Theme.danger
           : (row.entry.status === "warn" ? Theme.warn : Theme.textDim)
      font.pixelSize: 11; elide: Text.ElideRight
      horizontalAlignment: Text.AlignRight; Layout.maximumWidth: 150
    }
  }
  MouseArea {
    anchors.fill: parent; enabled: row.recognized
    cursorShape: Qt.PointingHandCursor
    onClicked: row.previewRequested()
  }
}
