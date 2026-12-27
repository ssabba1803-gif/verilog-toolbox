import QtQuick
import QtQuick.Layouts

// 파일을 아직 열지 않았을 때의 1단계 안내 카드.
GlassPanel {
  id: card
  property string statusText: ""
  property string errorText: ""
  signal openVerilogRequested()
  signal openExcelRequested()
  signal templateRequested()

  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 28
    spacing: 12
    Item { Layout.fillHeight: true }
    Text {
      text: "지정 포트만 직결하고 나머지는 0으로 채운 대체 모듈을 만듭니다"
      color: Theme.textMain
      font.pixelSize: 24
      font.bold: true
      Layout.alignment: Qt.AlignHCenter
    }
    Text {
      text: "Verilog(.v) 파일 또는 Port Extractor 5열 Excel(.xlsx)을 열면 "
            + "output 포트가 PREADY면 1'b1, 나머지는 0으로 채운 "
            + "<모듈명>_bypass.v를 만듭니다. Excel 오른쪽 Bypass 칸에 "
            + "input 포트 이름(직결)이나 상수(0xFF, 8'hA5 등)를 적으면 "
            + "그 규칙대로 연결합니다."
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
        text: "Verilog(.v) 열기"
        primary: true
        onClicked: card.openVerilogRequested()
      }
      PillButton {
        text: "Excel(.xlsx) 열기"
        highlight: true
        onClicked: card.openExcelRequested()
      }
      PillButton {
        text: "템플릿 다운로드"
        onClicked: card.templateRequested()
      }
    }
    Text {
      text: "또는 .v / .xlsx 파일을 이 창으로 끌어다 놓으세요."
      color: Theme.textDim
      font.pixelSize: 12
      Layout.alignment: Qt.AlignHCenter
    }
    Text {
      visible: card.errorText.length > 0
      text: card.errorText
      color: Theme.danger
      font.pixelSize: 12
      wrapMode: Text.WordWrap
      horizontalAlignment: Text.AlignHCenter
      Layout.fillWidth: true
    }
    Text {
      text: card.statusText
      color: Theme.textDim
      font.pixelSize: 12
      wrapMode: Text.WordWrap
      horizontalAlignment: Text.AlignHCenter
      Layout.fillWidth: true
    }
    Item { Layout.fillHeight: true }
  }
}
