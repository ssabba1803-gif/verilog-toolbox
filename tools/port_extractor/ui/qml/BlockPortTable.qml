import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 흰 캔버스 위 컴팩트 포트 표(Direction · Bit Depth · Signal Name ·
// Top Net Name · Top Type · Connected To). 방향·상태 색은 표와 통일한다.
Item {
  id: table
  property var rows: []

  function dirInk(d) {
    if (d === "input") { return "#0284C7" }
    if (d === "output") { return "#059669" }
    if (d === "inout") { return "#64748B" }
    return "#475569"
  }


  ColumnLayout {
    anchors.fill: parent
    spacing: 4
    RowLayout {
      Layout.fillWidth: true
      spacing: 6
      Text { text: "Direction"; color: "#475569"; font.pixelSize: 11
             Layout.preferredWidth: 62 }
      Text { text: "Bit Depth"; color: "#475569"; font.pixelSize: 11
             Layout.preferredWidth: 52 }
      Text { text: "Signal Name"; color: "#475569"; font.pixelSize: 11
             Layout.fillWidth: true }
      Text { text: "Top Net"; color: "#475569"; font.pixelSize: 11
             Layout.preferredWidth: 92 }
      Text { text: "Top Type"; color: "#475569"; font.pixelSize: 11
             Layout.preferredWidth: 48 }
      Text { text: "Connected To"; color: "#475569"; font.pixelSize: 11
             Layout.preferredWidth: 86 }
      Text { text: "점검"; color: "#475569"; font.pixelSize: 11
             Layout.preferredWidth: 170 }
    }
    Rectangle { Layout.fillWidth: true; height: 1; color: "#E2E8F0" }
    ListView {
      id: list
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      spacing: 2
      model: table.rows
      boundsBehavior: Flickable.StopAtBounds
      ScrollBar.vertical: ScrollBar {
        policy: ScrollBar.AsNeeded
        width: 9
        contentItem: Rectangle { implicitWidth: 6; radius: 3
          color: "#94A3B8" }
        background: Rectangle { implicitWidth: 9; color: "transparent" }
      }
      delegate: Rectangle {
        width: ListView.view.width
        height: 30
        radius: 8
        color: index % 2 === 0 ? "#F8FAFC" : "transparent"
        RowLayout {
          anchors.fill: parent
          anchors.leftMargin: 4
          anchors.rightMargin: 4
          spacing: 6
          Text { text: modelData.direction || ""
                 color: table.dirInk(modelData.direction || "")
                 font.pixelSize: 12; font.bold: true
                 Layout.preferredWidth: 62; elide: Text.ElideRight }
          Text { text: modelData.bitDepth || ""; color: "#0F172A"
                 font.pixelSize: 12; Layout.preferredWidth: 52 }
          Text { text: modelData.name || ""; color: "#0F172A"
                 font.pixelSize: 12; Layout.fillWidth: true
                 elide: Text.ElideRight }
          Text { text: modelData.topNet || ""; color: "#0F172A"
                 font.pixelSize: 12; Layout.preferredWidth: 92
                 elide: Text.ElideRight }
          Text { text: modelData.topType || ""; color: "#475569"
                 font.pixelSize: 12; Layout.preferredWidth: 48
                 elide: Text.ElideRight }
          Text { text: modelData.connectedTo || ""; color: "#475569"
                 font.pixelSize: 12; Layout.preferredWidth: 86
                 elide: Text.ElideRight }
          Text { text: modelData.checkNote || ""; color: "#D97706"
                 font.pixelSize: 11; Layout.preferredWidth: 170
                 elide: Text.ElideRight }
        }
      }
    }
    Text { visible: list.count === 0; Layout.fillWidth: true
           Layout.fillHeight: true; horizontalAlignment: Text.AlignHCenter
           verticalAlignment: Text.AlignVCenter
           text: "표시할 포트가 없습니다"; color: "#475569"; font.pixelSize: 12 }
  }
}
