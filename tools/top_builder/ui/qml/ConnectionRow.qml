import QtQuick
import QtQuick.Layouts

// 연결 점검 한 줄: 문제(미연결/오류) + 인라인 편집 칸.
Rectangle {
  id: row
  property var entry: modelData
  width: ListView.view ? ListView.view.width
      - (ListView.view.contentHeight > ListView.view.height ? 12 : 0) : 0
  height: body.implicitHeight + 16
  radius: 10
  color: "#0AFFFFFF"
  border.width: 1
  border.color: row.entry && row.entry.edited === true ? "#668B5CF6"
                                                       : "#18FFFFFF"
  ColumnLayout {
    id: body
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.top: parent.top
    anchors.margins: 8
    spacing: 4
    RowLayout {
      Layout.fillWidth: true
      spacing: 6
      Text {
        text: row.entry ? row.entry.badge : ""
        color: row.entry && row.entry.unconnected === true ? Theme.warn
                                                           : Theme.danger
        font.pixelSize: 11
        font.bold: true
      }
      Text {
        text: row.entry ? row.entry.where : ""
        color: Theme.textBody
        font.family: Theme.mono
        font.pixelSize: 10
      }
      Text {
        text: row.entry ? row.entry.portText : ""
        color: Theme.textMain
        font.family: Theme.mono
        font.pixelSize: 10
        elide: Text.ElideRight
        Layout.fillWidth: true
      }
      Rectangle {
        visible: row.entry && row.entry.edited === true
        radius: 6
        implicitHeight: 20
        implicitWidth: 44
        color: "#268B5CF6"
        Text {
          anchors.centerIn: parent
          text: "수정됨"
          color: Theme.accent
          font.pixelSize: 10
          font.bold: true
        }
      }
      PillButton {
        visible: row.entry && row.entry.edited === true
        text: "원래대로"
        implicitHeight: 22
        onClicked: topBuilder.resetRowEdit(row.entry.file, row.entry.row)
      }
    }
    Text {
      text: "원인: " + ((row.entry && row.entry.causeText) || "")
      color: Theme.textMain
      font.pixelSize: 11
      wrapMode: Text.WordWrap
      Layout.fillWidth: true
    }
    Text {
      text: "해결: " + ((row.entry && row.entry.actionText) || "")
      color: Theme.textBody
      font.pixelSize: 10
      wrapMode: Text.WordWrap
      Layout.fillWidth: true
    }
    ConnectionEditFields { entry: row.entry }
  }
}
