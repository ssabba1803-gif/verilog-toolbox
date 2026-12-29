import QtQuick
import QtQuick.Layouts

// 파일을 열기 전(또는 파일 오류) 안내 카드 + 템플릿/열기 버튼.
Rectangle {
  id: card
  property string statusText: ""
  property string errorText: ""
  signal templateRequested()
  signal openRequested()

  radius: Theme.radius
  color: Theme.panel
  border.width: 1
  border.color: errorText.length > 0 ? "#7F1D1D" : Theme.borderMid

  ColumnLayout {
    anchors.centerIn: parent
    width: Math.min(parent.width - 60, 580)
    spacing: 12

    Image {
      Layout.alignment: Qt.AlignHCenter
      width: 46
      height: 46
      source: "icons/excel_open.svg"
      sourceSize.width: 92
      sourceSize.height: 92
      fillMode: Image.PreserveAspectFit
    }
    Text {
      Layout.fillWidth: true
      horizontalAlignment: Text.AlignHCenter
      text: "APB 주소 맵 Excel(.xlsx)을 여세요"
      color: Theme.textMain
      font.pixelSize: 18
      font.bold: true
    }
    Text {
      Layout.fillWidth: true
      horizontalAlignment: Text.AlignHCenter
      wrapMode: Text.Wrap
      text: "SubTop · Algorithm · BASE · END · Description 열만 있으면 "
            + "apb_demux_<SubTop>.v 와 global_define.vh 를 자동 생성합니다. "
            + "Define 열은 없습니다(Algorithm 으로 100% 자동 생성)."
      color: Theme.textBody
      font.pixelSize: 12
    }
    Text {
      visible: card.errorText.length > 0
      Layout.fillWidth: true
      horizontalAlignment: Text.AlignHCenter
      wrapMode: Text.Wrap
      text: card.errorText
      color: Theme.danger
      font.pixelSize: 12
    }
    Text {
      visible: card.errorText.length === 0 && card.statusText.length > 0
      Layout.fillWidth: true
      horizontalAlignment: Text.AlignHCenter
      wrapMode: Text.Wrap
      text: card.statusText
      color: Theme.textDim
      font.pixelSize: 12
    }
    RowLayout {
      Layout.alignment: Qt.AlignHCenter
      spacing: 10
      PillButton {
        text: "Excel 템플릿 다운로드"
        iconSource: "icons/excel_template.svg"
        tip: "샘플 SubTop 7종(A1A~A2B2) 예시가 든 템플릿"
        onClicked: card.templateRequested()
      }
      PillButton {
        text: "Excel 열기"
        iconSource: "icons/excel_open.svg"
        tip: "APB 주소 맵 Excel(.xlsx) 열기"
        highlight: true
        onClicked: card.openRequested()
      }
    }
  }
}
