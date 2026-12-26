import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

GlassPanel {
  id: list
  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 14
    spacing: 8

    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Text {
        text: "감지된 파일"
        color: Theme.textMain
        font.pixelSize: 15
        font.bold: true
        Layout.fillWidth: true
      }
      Text {
        text: (topBuilder.ui.recognizedCount || 0) + " / "
              + (topBuilder.ui.fileCount || 0)
        color: Theme.textDim
        font.pixelSize: 12
      }
    }
    ListView {
      id: files
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      spacing: 4
      ScrollBar.vertical: ScrollBar {}
      model: topBuilder.ui.files
      delegate: FileRow {}
    }
    Text {
      visible: (topBuilder.ui.fileCount || 0) === 0
      text: "폴더에 .xlsx 파일이 없습니다."
      color: Theme.textDim
      font.pixelSize: 13
      Layout.alignment: Qt.AlignHCenter
    }
  }
}
