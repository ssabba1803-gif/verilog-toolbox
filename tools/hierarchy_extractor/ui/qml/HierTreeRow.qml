import QtQuick

// 트리 한 행: 들여쓰기 + ▾/▸/• 토글 + 라벨 + (하위 N) 배지 + 검색 하이라이트.
Rectangle {
  id: row
  property var rowData: ({})
  readonly property bool isMatch: row.rowData.match === true
  readonly property bool hasChildren: row.rowData.hasChildren === true
  readonly property int indent: 6 + (row.rowData.depth || 0) * 16

  implicitHeight: 24
  radius: 6
  color: row.isMatch ? "#33E03E63"
                     : (mouse.containsMouse ? "#0EFFFFFF" : "transparent")

  Row {
    anchors.verticalCenter: parent.verticalCenter
    x: row.indent
    spacing: 6
    Text {
      width: 18
      horizontalAlignment: Text.AlignHCenter
      anchors.verticalCenter: parent.verticalCenter
      text: row.hasChildren
            ? (row.rowData.expanded === true ? "▾" : "▸") : "•"
      color: row.hasChildren ? Theme.accent : Theme.textDim
      font.pixelSize: 12
      font.bold: row.hasChildren
    }
    Text {
      anchors.verticalCenter: parent.verticalCenter
      width: Math.min(implicitWidth, row.width - row.indent - 96)
      text: row.rowData.label || ""
      color: row.isMatch ? Theme.accent : Theme.textMain
      font.pixelSize: 12
      font.bold: row.isMatch
      font.family: Theme.mono
      elide: Text.ElideRight
    }
    Rectangle {
      visible: row.hasChildren && row.rowData.expanded !== true
      anchors.verticalCenter: parent.verticalCenter
      height: 16
      width: badge.text.length > 0 ? badge.implicitWidth + 10 : 0
      radius: 6
      color: "#14FFFFFF"
      Text {
        id: badge
        anchors.centerIn: parent
        text: "하위 " + (row.rowData.childCount || 0)
        color: Theme.textDim
        font.pixelSize: 10
      }
    }
  }
  MouseArea {
    id: mouse
    anchors.fill: parent
    hoverEnabled: true
    cursorShape: row.hasChildren ? Qt.PointingHandCursor : Qt.ArrowCursor
    onClicked: {
      if (row.hasChildren) { hierExtractor.toggleTreeNode(row.rowData.path) }
    }
  }
}
