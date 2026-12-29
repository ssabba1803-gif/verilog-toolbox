import QtQuick
import QtQuick.Layouts

GlassPanel {
  id: bar
  property string folderName: ""
  property string statusText: ""
  property string errorText: ""
  signal folderRequested()
  signal rebuildRequested()

  implicitHeight: 64

  RowLayout {
    anchors.fill: parent
    anchors.margins: 12
    spacing: 12
    ColumnLayout {
      Layout.fillWidth: true
      spacing: 2
      Text {
        text: bar.folderName
        color: Theme.textMain
        font.pixelSize: 14
        font.bold: true
        elide: Text.ElideMiddle
        Layout.fillWidth: true
      }
      Text {
        text: bar.errorText.length > 0 ? bar.errorText : bar.statusText
        color: bar.errorText.length > 0 ? Theme.danger : Theme.textDim
        font.pixelSize: 12
        elide: Text.ElideRight
        Layout.fillWidth: true
      }
    }
    PillButton {
      text: "폴더 열기"
      iconSource: "icons/folder_open.svg"
      tip: "다른 폴더 선택"
      onClicked: bar.folderRequested()
    }
    PillButton {
      text: "다시 조립"
      iconSource: "icons/refresh.svg"
      tip: "폴더를 다시 읽어 Top Verilog 재생성"
      highlight: true
      onClicked: bar.rebuildRequested()
    }
  }
}
