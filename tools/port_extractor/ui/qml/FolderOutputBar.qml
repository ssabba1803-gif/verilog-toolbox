import QtQuick
import QtQuick.Layouts

// 일괄 추출 출력 폴더 표시 + 폴더 변경 + [일괄 Excel 저장] + [새로 선택].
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
      iconSource: "icons/folder.svg"
      tip: "일괄 Excel 저장 폴더 선택"
      onClicked: bar.changeDirRequested()
    }
    PillButton {
      text: "일괄 Excel 내보내기"
      iconSource: "icons/excel_white.svg"
      tip: "체크한 파일을 한꺼번에 Excel로 저장"
      primary: true
      enabled: (bar.ui.selectedCount || 0) > 0 && bar.ui.busy !== true
      onClicked: portExtractor.folder.saveBatch()
    }
    PillButton {
      text: "새로 선택"
      iconSource: "icons/file_plus.svg"
      tip: "다른 파일·폴더 선택"
      onClicked: portExtractor.reset()
    }
  }
}
