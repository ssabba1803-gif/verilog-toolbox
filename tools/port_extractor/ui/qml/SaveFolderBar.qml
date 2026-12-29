import QtQuick
import QtQuick.Layouts
import QtQuick.Dialogs

// 단일 파일 Excel 저장 폴더·기본 파일명 표시 + 폴더 변경 + 기본 복원.
GlassPanel {
  id: bar
  property var ui: ({})

  implicitHeight: 54
  Layout.fillWidth: true

  FolderDialog {
    id: dirDialog
    title: "Excel 저장 폴더 선택"
    onAccepted: portExtractor.setSaveDir(selectedFolder)
  }

  RowLayout {
    anchors.fill: parent
    anchors.margins: 10
    spacing: 8
    ColumnLayout {
      spacing: 0
      Layout.fillWidth: true
      Text {
        text: "저장 폴더 · 파일명"
        color: Theme.textDim
        font.pixelSize: 10
      }
      Text {
        Layout.fillWidth: true
        text: bar.ui.savePath || ""
        color: Theme.textBody
        font.pixelSize: 12
        elide: Text.ElideMiddle
      }
    }
    PillButton {
      text: "저장 폴더 변경"
      iconSource: "icons/folder.svg"
      tip: "Excel을 저장할 폴더 선택"
      onClicked: dirDialog.open()
    }
    PillButton {
      text: "기본 폴더"
      iconSource: "icons/rotate.svg"
      tip: "기본 저장 폴더로 되돌리기"
      enabled: bar.ui.saveDirDefault !== true
      onClicked: portExtractor.resetSaveDir()
    }
  }
}
