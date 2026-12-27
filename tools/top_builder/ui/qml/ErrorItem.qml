import QtQuick
import QtQuick.Layouts

// ErrorDialog의 한 줄. modelData = { where, cause, action } 맵.
Rectangle {
  id: errRow
  property var entry: modelData

  width: ListView.view ? ListView.view.width : 0
  height: body.implicitHeight + 24
  radius: 10
  color: "#14FFFFFF"
  border.width: 1
  border.color: "#22FFFFFF"

  ColumnLayout {
    id: body
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.top: parent.top
    anchors.margins: 12
    spacing: 3
    Text {
      text: (errRow.entry ? errRow.entry.hint : "") + " "
            + (errRow.entry ? errRow.entry.where : "")
      color: Theme.danger
      font.pixelSize: 12
      font.family: Theme.mono
      Layout.fillWidth: true
      wrapMode: Text.WrapAnywhere
    }
    Text {
      text: "원인: " + (errRow.entry ? errRow.entry.cause : "")
      color: Theme.textMain
      font.pixelSize: 13
      wrapMode: Text.WordWrap
      Layout.fillWidth: true
    }
    Text {
      text: "해결: " + (errRow.entry ? errRow.entry.action : "")
      color: Theme.textBody
      font.pixelSize: 12
      wrapMode: Text.WordWrap
      Layout.fillWidth: true
    }
  }
}
