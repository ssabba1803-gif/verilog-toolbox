import QtQuick
import QtQuick.Layouts

// 파일을 아직 열지 않았을 때의 안내 카드.
GlassPanel {
  id: card
  property string statusText: ""
  property string errorText: ""
  signal openRequested()

  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 28
    spacing: 12
    Item { Layout.fillHeight: true }
    Text {
      text: "RTL 모듈을 스텁(Stub)으로 바꿔 드립니다"
      color: Theme.textMain
      font.pixelSize: 24
      font.bold: true
      Layout.alignment: Qt.AlignHCenter
    }
    Text {
      text: "Verilog(.v) 모듈 파일 하나를 열면 내부 인스턴스와 로직을 지우고 "
            + "모듈 선언·포트 목록·파라미터는 그대로 둔 채 출력만 고정합니다. "
            + "일반 output은 0, APB PREADY는 1'b1, 비디오 데이터 쌍은 "
            + "1-clk FF로 통과시키며 모든 모드는 아래 표에서 직접 바꿀 수 "
            + "있습니다."
      color: Theme.textBody
      font.pixelSize: 14
      horizontalAlignment: Text.AlignHCenter
      wrapMode: Text.Wrap
      Layout.fillWidth: true
    }
    RowLayout {
      Layout.alignment: Qt.AlignHCenter
      spacing: 12
      PillButton {
        objectName: "stubOpenCardButton"
        text: "Verilog(.v) 열기"
        primary: true
        iconSource: "icons/file_white.svg"
        tip: "Verilog(.v) 모듈 파일 열기"
        onClicked: card.openRequested()
      }
    }
    Text {
      text: "또는 .v 파일을 이 창으로 끌어다 놓으세요."
      color: Theme.textDim
      font.pixelSize: 12
      Layout.alignment: Qt.AlignHCenter
    }
    Text {
      visible: card.errorText.length > 0
      text: card.errorText
      color: Theme.danger
      font.pixelSize: 12
      wrapMode: Text.Wrap
      horizontalAlignment: Text.AlignHCenter
      Layout.fillWidth: true
    }
    Text {
      text: card.statusText
      color: Theme.textDim
      font.pixelSize: 12
      wrapMode: Text.Wrap
      horizontalAlignment: Text.AlignHCenter
      Layout.fillWidth: true
    }
    Item { Layout.fillHeight: true }
  }
}
