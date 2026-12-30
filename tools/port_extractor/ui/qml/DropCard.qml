import QtQuick
import QtQuick.Layouts
import QtQuick.Dialogs

// 시작 화면: RTL 폴더 열기(드롭 포함)만 지원한다.
GlassPanel {
  id: card
  property string statusText: ""
  property string errorText: ""
  property var ui: ({})
  signal folderChosen(string path)
  signal pathDropped(string path)

  strong: true

  FolderDialog {
    id: folderDialog
    title: "일괄 추출할 RTL 폴더 선택"
    onAccepted: card.folderChosen(selectedFolder)
  }

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 22
    spacing: 10

    Text {
      text: "Verilog Port Extractor"
      color: Theme.textMain
      font.pixelSize: 30
      font.bold: true
      Layout.alignment: Qt.AlignHCenter
    }
    Text {
      text: "RTL 폴더를 열면 하위 Verilog(.v/.sv) 파일을 골라 5열 Ports Excel로 "
            + "일괄 저장합니다. `include 헤더(.vh/.svh)는 같은 폴더·inc/에서 "
            + "자동으로 찾습니다."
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
        text: "폴더 열기"; primary: true; iconSource: "icons/folder_open_white.svg"
        tip: "RTL 폴더 일괄 추출"; onClicked: folderDialog.open()
      }
    }
    Text {
      text: "RTL 폴더를 드롭하거나 폴더 열기를 누르세요."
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
        card.pathDropped(drop.urls[0])
      }
    }
  }
}
