import QtQuick
import QtQuick.Layouts
import QtQuick.Dialogs

// 폴더 일괄 추출 미리보기: 인식된 .v/.sv(하이라이트·기본 체크)와 제외 파일 목록.
Item {
  id: screen
  property var ui: ({})

  FolderDialog {
    id: outDialog
    title: "일괄 Excel 저장 폴더 선택"
    onAccepted: portExtractor.folder.setOutputDir(selectedFolder)
  }

  ColumnLayout {
    anchors.fill: parent
    spacing: 10
    FolderHeader { ui: screen.ui }
    ListView {
      id: list
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      spacing: 4
      model: screen.ui.entries || []
      delegate: FolderRow {
        width: list.width
        entry: modelData
        onToggled: function (v) {
          portExtractor.folder.setItemChecked(index, v)
        }
      }
    }
    Text {
      visible: list.count === 0 && (screen.ui.errorText || "").length === 0
      Layout.fillWidth: true
      text: "이 폴더에 .v/.sv 파일이 없습니다."
      color: Theme.textDim
      font.pixelSize: 13
    }
    FolderOutputBar {
      ui: screen.ui
      onChangeDirRequested: outDialog.open()
    }
    FolderBatchStatus { ui: screen.ui }
  }
}
