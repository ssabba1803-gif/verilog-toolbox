import QtQuick
import QtQuick.Layouts

// 폴더를 아직 열지 않았을 때의 ① 안내 카드.
GlassPanel {
  id: card
  property string statusText: ""
  property string errorText: ""
  signal folderRequested()
  signal filelistRequested()
  signal filesRequested()

  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 28
    spacing: 12
    Item { Layout.fillHeight: true }
    Text {
      text: "RTL 폴더 하나로 전체 계층 Excel과 문법 검사 .txt를 만듭니다"
      color: Theme.textMain
      font.pixelSize: 24
      font.bold: true
      Layout.alignment: Qt.AlignHCenter
    }
    Text {
      text: "내장 Verilog 파서가 .v/.sv를 파싱해 4시트 Excel(전체 계층 표 · "
            + "트리 보기 · 요약·점검 · 미연결 파일)과 문법 검사 .txt를 만듭니다. "
            + "헤더(.vh/.svh) 폴더는 자동 +incdir+, Top은 자동 탐색합니다."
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
        text: "폴더 열기"; primary: true; highlight: true
        iconSource: "icons/folder_open_white.svg"
        tip: "RTL 폴더 전체 계층 추출"; onClicked: card.folderRequested()
      }
      PillButton {
        text: ".f filelist 열기"; iconSource: "icons/file.svg"
        tip: "filelist(.f) 파일로 열기"; onClicked: card.filelistRequested()
      }
      PillButton {
        text: "파일 선택 (.v/.sv)"; iconSource: "icons/file_plus.svg"
        tip: "Verilog 파일 직접 선택"; onClicked: card.filesRequested()
      }
    }
    Text {
      text: "또는 RTL 폴더를 이 창으로 끌어다 놓으세요."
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
