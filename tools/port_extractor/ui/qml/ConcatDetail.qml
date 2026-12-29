import QtQuick
import QtQuick.Layouts

// 연접(concat) 행을 펼쳤을 때 보여 주는 비트별 구성.
Rectangle {
  id: detail
  property var items: []

  implicitHeight: 30 + Math.max(1, items.length) * 21
  color: "#0DFFFFFF"
  radius: 8
  border.width: 1
  border.color: Theme.borderSoft

  ColumnLayout {
    anchors.fill: parent
    anchors.leftMargin: 44
    anchors.rightMargin: 10
    anchors.topMargin: 5
    anchors.bottomMargin: 5
    spacing: 0
    RowLayout {
      Layout.fillWidth: true
      spacing: 6
      Text { text: "Port Bits"; color: Theme.textDim; font.pixelSize: 11
             Layout.preferredWidth: 66 }
      Text { text: "Top Net"; color: Theme.textDim; font.pixelSize: 11
             Layout.fillWidth: true }
      Text { text: "Net Bits"; color: Theme.textDim; font.pixelSize: 11
             Layout.preferredWidth: 58 }
      Text { text: "비트 출처"; color: Theme.textDim; font.pixelSize: 11
             Layout.preferredWidth: 58 }
      Text { text: "Type"; color: Theme.textDim; font.pixelSize: 11
             Layout.preferredWidth: 42 }
    }
    Repeater {
      model: detail.items
      delegate: RowLayout {
        Layout.fillWidth: true
        Layout.preferredHeight: 21
        spacing: 6
        Text { text: modelData.portBits || ""; color: Theme.dirInput
               font.pixelSize: 12; Layout.preferredWidth: 66
               elide: Text.ElideRight }
        Text { text: modelData.netName || ""; color: Theme.textMain
               font.pixelSize: 12; Layout.fillWidth: true
               elide: Text.ElideRight }
        Text { text: modelData.netBits || ""; color: Theme.textBody
               font.pixelSize: 12; Layout.preferredWidth: 58 }
        Text { text: modelData.bitSource || ""; color: Theme.textBody
               font.pixelSize: 12; Layout.preferredWidth: 58 }
        Text { text: modelData.type || ""; color: Theme.textDim
               font.pixelSize: 12; Layout.preferredWidth: 42 }
      }
    }
    Text {
      visible: detail.items.length === 0
      Layout.fillWidth: true
      text: "연접 분해 정보가 없습니다"
      color: Theme.textDim
      font.pixelSize: 12
    }
  }
}
