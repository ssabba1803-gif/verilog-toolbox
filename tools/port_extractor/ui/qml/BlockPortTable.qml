import QtQuick
import QtQuick.Layouts

// 폴더 미리보기용 컴팩트 6열 포트 표(Direction · Bit Depth · Signal Name ·
// Top Net Name · Top Type · Connected To).
Item {
  id: table
  property var rows: []

  ColumnLayout {
    anchors.fill: parent
    spacing: 4
    RowLayout {
      Layout.fillWidth: true
      spacing: 6
      Text { text: "Direction"; color: Theme.textDim; font.pixelSize: 11
             Layout.preferredWidth: 62 }
      Text { text: "Bit Depth"; color: Theme.textDim; font.pixelSize: 11
             Layout.preferredWidth: 52 }
      Text { text: "Signal Name"; color: Theme.textDim; font.pixelSize: 11
             Layout.fillWidth: true }
      Text { text: "Top Net"; color: Theme.textDim; font.pixelSize: 11
             Layout.preferredWidth: 92 }
      Text { text: "Top Type"; color: Theme.textDim; font.pixelSize: 11
             Layout.preferredWidth: 48 }
      Text { text: "Connected To"; color: Theme.textDim; font.pixelSize: 11
             Layout.preferredWidth: 86 }
      Text { text: "점검"; color: Theme.textDim; font.pixelSize: 11
             Layout.preferredWidth: 170 }
    }
    Rectangle { Layout.fillWidth: true; height: 1; color: "#30FFFFFF" }
    ListView {
      id: list
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      spacing: 2
      model: table.rows
      delegate: Rectangle {
        width: ListView.view.width
        height: 30
        radius: 7
        color: index % 2 === 0 ? "#0AFFFFFF" : "transparent"
        RowLayout {
          anchors.fill: parent
          anchors.leftMargin: 4
          anchors.rightMargin: 4
          spacing: 6
          Text { text: modelData.direction || ""; color: Theme.textBody
                 font.pixelSize: 12; Layout.preferredWidth: 62
                 elide: Text.ElideRight }
          Text { text: modelData.bitDepth || ""; color: Theme.textMain
                 font.pixelSize: 12; Layout.preferredWidth: 52 }
          Text { text: modelData.name || ""; color: Theme.textMain
                 font.pixelSize: 12; Layout.fillWidth: true
                 elide: Text.ElideRight }
          Text { text: modelData.topNet || ""; color: Theme.textMain
                 font.pixelSize: 12; Layout.preferredWidth: 92
                 elide: Text.ElideRight }
          Text { text: modelData.topType || ""; color: Theme.textBody
                 font.pixelSize: 12; Layout.preferredWidth: 48
                 elide: Text.ElideRight }
          Text { text: modelData.connectedTo || ""; color: Theme.accent
                 font.pixelSize: 12; Layout.preferredWidth: 86
                 elide: Text.ElideRight }
          Text { text: modelData.checkNote || ""; color: Theme.warn
                 font.pixelSize: 11; Layout.preferredWidth: 170
                 elide: Text.ElideRight }
        }
      }
    }
    Text {
      visible: list.count === 0
      Layout.fillWidth: true
      Layout.fillHeight: true
      horizontalAlignment: Text.AlignHCenter
      verticalAlignment: Text.AlignVCenter
      text: "표시할 포트가 없습니다"
      color: Theme.textDim
      font.pixelSize: 12
    }
  }
}
