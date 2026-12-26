import QtQuick
import QtQuick.Layouts

// FileList의 한 줄. modelData = { fileName, recognized, note } 맵.
Rectangle {
  id: row
  property var entry: modelData
  readonly property bool ok: row.entry && row.entry.recognized === true

  width: ListView.view ? ListView.view.width : 0
  height: 44
  radius: 8
  color: "#0AFFFFFF"

  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 10
    anchors.rightMargin: 10
    spacing: 10
    Text {
      text: row.ok ? "✔" : "⛔"
      color: row.ok ? Theme.accent : Theme.danger
      font.pixelSize: 13
    }
    ColumnLayout {
      Layout.fillWidth: true
      spacing: 1
      Text {
        text: row.entry ? row.entry.fileName : ""
        color: Theme.textMain
        font.pixelSize: 12
        font.family: Theme.mono
        elide: Text.ElideMiddle
        Layout.fillWidth: true
      }
      Text {
        text: row.entry ? row.entry.note : ""
        color: row.ok ? Theme.textDim : Theme.danger
        font.pixelSize: 11
        elide: Text.ElideRight
        Layout.fillWidth: true
      }
    }
  }
}
