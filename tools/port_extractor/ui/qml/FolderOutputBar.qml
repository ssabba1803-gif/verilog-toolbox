import QtQuick
import QtQuick.Layouts

// 일괄 추출 출력 폴더 표시 + 폴더 변경/열기 + [일괄 Excel 저장].
GlassPanel {
  id: bar
  property var ui: ({})
  signal changeDirRequested()

  implicitHeight: 56
  Layout.fillWidth: true

  RowLayout {
    anchors.fill: parent
    anchors.margins: 10
    spacing: 8
    ColumnLayout {
      spacing: 0
      Layout.fillWidth: true
      Text {
        text: "출력 폴더"
        color: Theme.textDim
        font.pixelSize: 10
      }
      Text {
        Layout.fillWidth: true
        text: bar.ui.outputDir || ""
        color: Theme.textBody
        font.pixelSize: 12
        elide: Text.ElideMiddle
      }
    }
    PillButton {
      text: "출력 폴더 변경"
      onClicked: bar.changeDirRequested()
    }
    PillButton {
      text: "폴더 열기"
      onClicked: portExtractor.folder.openOutputFolder()
    }
    PillButton {
      text: "일괄 Excel 저장"
      primary: true
      enabled: (bar.ui.selectedCount || 0) > 0 && bar.ui.busy !== true
      onClicked: portExtractor.folder.saveBatch()
    }
    PillButton {
      text: "새로 선택"
      onClicked: portExtractor.reset()
    }
  }
}
