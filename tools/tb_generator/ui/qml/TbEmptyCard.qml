import QtQuick
import QtQuick.Layouts

// 파일을 아직 열지 않았을 때의 1단계 안내 카드.
GlassPanel {
  id: card
  property string statusText: ""
  property string errorText: ""
  signal openVerilogRequested()
  signal openExcelRequested()

  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 28
    spacing: 12
    Item { Layout.fillHeight: true }
    Text {
      text: "테스트벤치(tb_*.v) 틀을 자동으로 만들어 드립니다"
      color: Theme.textMain
      font.pixelSize: 24
      font.bold: true
      Layout.alignment: Qt.AlignHCenter
    }
    Text {
      text: "Verilog(.v) 파일 또는 Port Extractor가 저장한 5열 Excel(.xlsx)을 "
            + "열면 포트를 읽어 클럭·리셋·입출력 선언과 DUT 연결, "
            + "apply_reset·wait_cycles 태스크가 든 순수 Verilog-2001 "
            + "테스트벤치 틀을 만듭니다."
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
        text: "Verilog(.v) 열기"; primary: true
        iconSource: "icons/file_white.svg"; tip: "Verilog(.v/.sv) 파일 열기"
        onClicked: card.openVerilogRequested()
      }
      PillButton {
        text: "Excel(.xlsx) 열기"; highlight: true
        iconSource: "icons/excel.svg"; tip: "Port Extractor 5열 Excel 열기"
        onClicked: card.openExcelRequested()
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
