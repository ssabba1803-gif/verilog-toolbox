import QtQuick
import QtQuick.Layouts

// 파일을 아직 열지 않았을 때의 ① 안내 카드.
GlassPanel {
  id: card
  property string statusText: ""
  property string errorText: ""
  signal openExcelRequested()
  signal templateRequested()
  signal convertRequested()

  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 28
    spacing: 12
    Item { Layout.fillHeight: true }
    Text {
      text: "`ifdef FPGA_MEM 하나로 Xilinx IP와 시뮬 모델을 함께 만듭니다"
      color: Theme.textMain
      font.pixelSize: 24
      font.bold: true
      Layout.alignment: Qt.AlignHCenter
    }
    Text {
      text: "Excel(.xlsx)을 열면 SRAM_1P · SRAM_2P · ROM · SDRAM · DRAM "
            + "메모리 래퍼 .v, Vivado IP용 create_<모듈명>_ip.tcl, ROM "
            + "초기값 .hex ↔ .coe를 한 번에 만듭니다. [템플릿 다운로드]에는 "
            + "5종 예시가 들어 있습니다."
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
        text: "Excel(.xlsx) 열기"; primary: true; highlight: true
        iconSource: "icons/excel_white.svg"; tip: "메모리 설정 Excel 열기"
        onClicked: card.openExcelRequested()
      }
      PillButton {
        text: "템플릿 다운로드"; iconSource: "icons/download.svg"
        tip: "5종 메모리 예시 Excel 받기"; onClicked: card.templateRequested()
      }
      PillButton {
        text: ".hex ↔ .coe 변환"; iconSource: "icons/swap.svg"
        tip: "초기값 파일 변환"; onClicked: card.convertRequested()
      }
    }
    Text {
      text: "또는 .xlsx 파일을 이 창으로 끌어다 놓으세요."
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
