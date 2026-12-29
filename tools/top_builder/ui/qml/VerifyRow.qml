import QtQuick
import QtQuick.Layouts

// L1 검증 결과 한 줄: 상태·대상·기대/실제 요약. 누르면 상세를 본다.
Rectangle {
  id: row
  property var entry: modelData
  signal picked()
  width: ListView.view ? ListView.view.width
      - (ListView.view.contentHeight > ListView.view.height ? 12 : 0) : 0
  height: body.implicitHeight + 14
  radius: 10
  color: "#0AFFFFFF"
  border.width: 1
  border.color: row.entry && row.entry.isFail === true
                ? "#44EF4444" : "#18FFFFFF"
  ColumnLayout {
    id: body
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.top: parent.top
    anchors.margins: 8
    spacing: 3
    RowLayout {
      Layout.fillWidth: true
      spacing: 6
      Text {
        text: row.entry ? row.entry.status : ""
        color: row.entry && row.entry.isFail === true ? Theme.danger
              : (row.entry && row.entry.isWarn === true
                 ? Theme.warn : Theme.success)
        font.pixelSize: 11
        font.bold: true
      }
      Text {
        text: row.entry ? row.entry.target : ""
        color: Theme.textMain
        font.family: Theme.mono
        font.pixelSize: 10
        elide: Text.ElideRight
        Layout.fillWidth: true
      }
      Text {
        text: row.entry ? row.entry.label : ""
        color: Theme.textDim
        font.pixelSize: 10
      }
    }
    Text {
      text: row.entry && row.entry.isFail === true
            ? row.entry.message
            : ("기대 " + (row.entry ? row.entry.expected : "")
               + " → 실제 " + (row.entry ? row.entry.actual : ""))
      color: Theme.textBody
      font.pixelSize: 10
      elide: Text.ElideRight
      Layout.fillWidth: true
    }
  }
  MouseArea {
    anchors.fill: parent
    cursorShape: Qt.PointingHandCursor
    onClicked: row.picked()
  }
}
