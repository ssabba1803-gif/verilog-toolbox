import QtQuick
import QtQuick.Layouts

// ② 메모리 요약 카드: 종류 · Depth×Width · IP 모듈명 · 모드 + 포트 매핑 미리보기.
GlassPanel {
  id: card
  property var ui: ({})
  property var ports: []

  implicitHeight: 132

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 12
    spacing: 6
    MemSummaryChips { ui: card.ui }
    Text {
      text: "Role/IP Port 매핑 (Signal → IP Port)"
      color: Theme.textDim
      font.pixelSize: 11
    }
    Flow {
      Layout.fillWidth: true
      Layout.fillHeight: true
      spacing: 6
      Repeater {
        model: card.ports
        delegate: Rectangle {
          radius: 8
          implicitHeight: 24
          implicitWidth: mapText.implicitWidth + 16
          color: modelData.auto === true ? "#18E03E63" : "#0AFFFFFF"
          border.width: 1
          border.color: modelData.auto === true ? "#55E03E63"
                                                : "#18FFFFFF"
          Text {
            id: mapText
            anchors.centerIn: parent
            text: modelData.signal + "→" + modelData.role + " "
                  + modelData.dir.charAt(0).toUpperCase() + "["
                  + modelData.width + "]"
            color: Theme.textBody
            font.family: Theme.mono
            font.pixelSize: 11
          }
        }
      }
    }
  }
}
