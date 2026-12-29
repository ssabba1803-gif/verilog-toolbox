import QtQuick
import QtQuick.Layouts
import QtQuick.Dialogs

GlassPanel {
  id: card
  property string statusText: ""
  property string errorText: ""
  property var ui: ({})
  signal fileChosen(string path)

  strong: true

  FileDialog {
    id: dialog
    title: "Verilog 파일 선택"
    nameFilters: ["Verilog (*.v *.sv)", "모든 파일 (*)"]
    onAccepted: card.fileChosen(selectedFile)
  }
  FolderDialog {
    id: folderDialog
    title: "일괄 추출할 Verilog 폴더 선택"
    onAccepted: card.fileChosen(selectedFolder)
  }

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 28
    spacing: 14

    Text {
      text: "Verilog Port Extractor"
      color: Theme.textMain
      font.pixelSize: 30
      font.bold: true
      Layout.alignment: Qt.AlignHCenter
    }
    Text {
      text: "Verilog(.v/.sv) 파일은 최상위 모듈 포트를 미리보기로 보여 주고, "
            + "폴더는 하위 .v/.sv 파일을 골라 5열 Ports Excel로 일괄 저장합니다. "
            + "`include 헤더(.vh/.svh)는 같은 폴더·inc/에서 자동으로 찾습니다."
      color: Theme.textBody
      font.pixelSize: 15
      horizontalAlignment: Text.AlignHCenter
      wrapMode: Text.Wrap
      Layout.fillWidth: true
    }
    RowLayout {
      Layout.alignment: Qt.AlignHCenter
      spacing: 12
      PillButton {
        text: "파일 선택"; primary: true; iconSource: "icons/file_white.svg"
        tip: "Verilog(.v/.sv) 파일 고르기"; onClicked: dialog.open()
      }
      PillButton {
        text: "폴더 열기"; iconSource: "icons/folder_open.svg"
        tip: "폴더 일괄 추출"; onClicked: folderDialog.open()
      }
    }
    Text {
      text: "또는 파일/폴더를 창으로 끌어다 놓으세요."
      color: Theme.textDim
      font.pixelSize: 13
      Layout.alignment: Qt.AlignHCenter
    }
    Text {
      text: card.statusText
      color: Theme.textDim
      font.pixelSize: 13
      Layout.alignment: Qt.AlignHCenter
    }
    Text {
      visible: card.errorText.length > 0
      Layout.fillWidth: true; wrapMode: Text.WordWrap
      text: card.errorText; color: Theme.danger; font.pixelSize: 12
      horizontalAlignment: Text.AlignHCenter
    }
  }

  DropArea {
    anchors.fill: parent
    onDropped: function (drop) {
      if (drop.hasUrls && drop.urls.length > 0) {
        card.fileChosen(drop.urls[0])
      }
    }
  }
}
