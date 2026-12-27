import QtQuick
import QtQuick.Layouts

// 버전 비교 결과 한 줄. entry = { mark, kind, module, port, before, after }.
Rectangle {
  id: row
  property var entry: modelData

  width: ListView.view ? ListView.view.width : 0
  height: 30
  radius: 6
  color: "#0AFFFFFF"

  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 8
    anchors.rightMargin: 8
    spacing: 8
    Text {
      text: row.entry ? row.entry.mark : ""
      color: row.entry && row.entry.mark === "+" ? "Theme.success"
          : (row.entry && row.entry.mark === "-" ? Theme.danger
          : (row.entry && row.entry.mark === "~" ? Theme.warn : "#BC8CFF"))
      font.pixelSize: 13
      font.bold: true
      Layout.preferredWidth: 16
    }
    Text {
      text: row.entry ? row.entry.kind : ""
      color: Theme.textDim
      font.pixelSize: 11
      Layout.preferredWidth: 64
    }
    Text {
      text: row.entry ? row.entry.module : ""
      color: Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideRight
      Layout.preferredWidth: 90
    }
    Text {
      text: row.entry ? row.entry.port : ""
      color: Theme.textMain
      font.pixelSize: 12
      elide: Text.ElideRight
      Layout.fillWidth: true
    }
    Text {
      text: row.entry ? row.entry.before : ""
      color: Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideRight
      Layout.preferredWidth: 110
    }
    Text {
      text: row.entry ? row.entry.after : ""
      color: Theme.textBody
      font.pixelSize: 11
      elide: Text.ElideRight
      Layout.preferredWidth: 110
    }
  }
}
