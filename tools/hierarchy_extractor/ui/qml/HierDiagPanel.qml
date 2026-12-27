import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 3단 오류 배지 패널: [Verilog 코드 수정] 위치 · 원인 · 해결.
GlassPanel {
  id: panel
  property var items: []

  implicitHeight: Math.min(40 + panel.items.length * 46, 132)

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 8
    spacing: 4
    Text {
      text: "진단 · 3단 오류 배지 (" + panel.items.length + "건)"
      color: Theme.textDim
      font.pixelSize: 11
    }
    ScrollView {
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      Column {
        width: panel.width - 20
        spacing: 4
        Repeater {
          model: panel.items
          delegate: Rectangle {
            width: parent.width
            height: itemText.implicitHeight + 8
            radius: 6
            color: "#0AFFFFFF"
            Text {
              id: itemText
              anchors.fill: parent
              anchors.margins: 4
              text: modelData
              color: modelData.indexOf("[ERROR]") >= 0
                     ? Theme.danger : Theme.warn
              font.pixelSize: 11
              wrapMode: Text.Wrap
            }
          }
        }
      }
    }
  }
}
