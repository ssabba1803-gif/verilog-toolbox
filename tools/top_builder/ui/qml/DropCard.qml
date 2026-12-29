import QtQuick
import QtQuick.Layouts

GlassPanel {
  id: card
  property string statusText: ""
  property string errorText: ""
  signal folderChosen(string path)
  signal folderRequested()

  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 32
    spacing: 14

    Text {
      text: "Top Gen"
      color: Theme.textMain
      font.pixelSize: 30
      font.bold: true
      Layout.alignment: Qt.AlignHCenter
    }
    Text {
      text: "폴더의 su<숫자>_<모듈명>.xlsx 파일들의 Top Net Name · "
            + "Top Type을 연결·검증해 하나의 순수 Verilog-2001 Top "
            + "모듈로 조립합니다."
      color: Theme.textBody
      font.pixelSize: 15
      horizontalAlignment: Text.AlignHCenter
      wrapMode: Text.WordWrap
      Layout.fillWidth: true
    }
    RowLayout {
      Layout.alignment: Qt.AlignHCenter
      spacing: 12
      PillButton {
        text: "폴더 열기"; primary: true; iconSource: "icons/folder_open_white.svg"
        tip: "su*.xlsx 폴더 열기"; onClicked: card.folderRequested()
      }
    }
    Text {
      text: "또는 폴더를 창으로 끌어다 놓으세요."
      color: Theme.textDim
      font.pixelSize: 13
      Layout.alignment: Qt.AlignHCenter
    }
    StatusBadge {
      visible: card.errorText.length > 0
      kind: "error"; label: card.errorText
      Layout.fillWidth: true
    }
    Text {
      text: card.statusText
      color: Theme.textDim
      font.pixelSize: 13
      wrapMode: Text.WordWrap
      horizontalAlignment: Text.AlignHCenter
      Layout.fillWidth: true
    }
  }

  DropArea {
    anchors.fill: parent
    onDropped: function (drop) {
      if (drop.hasUrls && drop.urls.length > 0) {
        card.folderChosen(drop.urls[0])
      }
    }
  }
}
