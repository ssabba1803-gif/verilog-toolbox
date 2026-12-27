import QtQuick
import QtQuick.Layouts

// 폴더/캐시를 아직 불러오지 않았을 때의 안내 카드.
GlassPanel {
  id: card
  property var ui: ({})
  signal cacheRequested()
  signal folderRequested()

  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 28
    spacing: 12
    Item { Layout.fillHeight: true }
    Text {
      text: "신호 하나로 Driver·Load 연결도를 그리고 PPT 도형으로 뽑습니다"
      color: Theme.textMain
      font.pixelSize: 24
      font.bold: true
      Layout.alignment: Qt.AlignHCenter
    }
    Text {
      text: "Hierarchy Extractor에서 폴더를 이미 여셨다면 [Hierarchy 캐시 사용] "
            + "한 번으로 재파싱 없이 즉시 시작합니다. 처음이라면 [폴더 열기]로 "
            + "RTL 폴더를 직접 여세요. 신호명은 비트 슬라이스(예: "
            + "irq_pending[3:0])까지 검색할 수 있습니다."
      color: Theme.textBody
      font.pixelSize: 14
      horizontalAlignment: Text.AlignHCenter
      wrapMode: Text.WordWrap
      Layout.fillWidth: true
    }
    RowLayout {
      Layout.alignment: Qt.AlignHCenter
      spacing: 12
      PillButton {
        text: "Hierarchy 캐시 사용"
        primary: card.ui.hierarchyAvailable === true
        highlight: true
        enabled: card.ui.hierarchyAvailable === true
        onClicked: card.cacheRequested()
      }
      PillButton {
        text: "폴더 열기"
        primary: card.ui.hierarchyAvailable !== true
        onClicked: card.folderRequested()
      }
    }
    Text {
      text: card.ui.hierarchyAvailable === true
            ? "Hierarchy Extractor 캐시가 준비되어 있습니다."
            : "Hierarchy Extractor에서 폴더를 열면 이 버튼이 활성화됩니다."
      color: Theme.textDim
      font.pixelSize: 12
      Layout.alignment: Qt.AlignHCenter
    }
    Text {
      visible: (card.ui.errorText || "").length > 0
      text: card.ui.errorText || ""
      color: Theme.danger
      font.pixelSize: 12
      wrapMode: Text.WordWrap
      horizontalAlignment: Text.AlignHCenter
      Layout.fillWidth: true
    }
    Text {
      text: card.ui.statusText || ""
      color: Theme.textDim
      font.pixelSize: 12
      wrapMode: Text.WordWrap
      horizontalAlignment: Text.AlignHCenter
      Layout.fillWidth: true
    }
    Item { Layout.fillHeight: true }
  }
}
