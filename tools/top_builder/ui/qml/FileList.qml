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
        text: "모듈 · 인스턴스"
        color: Theme.textMain
        font.pixelSize: 15
        font.bold: true
        Layout.fillWidth: true
      }
      Text {
        text: (topBuilder.ui.recognizedCount || 0) + " / "
              + (topBuilder.ui.fileCount || 0) + " · 인스턴스 "
              + (topBuilder.ui.instanceTotal || 0) + "개"
        color: Theme.textDim
        font.pixelSize: 12
      }
    }
    Text {
      Layout.fillWidth: true
      text: "같은 엑셀을 [+ 복제]로 여러 인스턴스로 만들 수 있고, 이름은 "
            + "엑셀 파일명 그대로입니다(쉼표로 직접 수정 가능). Bypass를 "
            + "켜면 모듈명이 <모듈명>_bypass로 바뀝니다."
      color: Theme.textDim
      font.pixelSize: 11
      wrapMode: Text.WordWrap
    }
    ListView {
      id: files
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      spacing: 6
      ScrollBar.vertical: ScrollBar {}
      model: topBuilder.ui.files
      delegate: ModuleRow {}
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
