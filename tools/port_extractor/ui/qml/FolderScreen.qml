import QtQuick
import QtQuick.Layouts
import QtQuick.Dialogs

// 폴더 일괄 추출 미리보기: 왼쪽 파일 목록 + 오른쪽 4:3 블록도 / 포트 표.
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
    RowLayout {
      Layout.fillWidth: true
      Layout.fillHeight: true
      spacing: 12
      ColumnLayout {
        Layout.fillWidth: true
        Layout.preferredWidth: 500
        Layout.fillHeight: true
        spacing: 8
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
            selected: index === (screen.ui.selectedIndex || -1)
            onToggled: function (v) {
              portExtractor.folder.setItemChecked(index, v)
            }
            onPreviewRequested: portExtractor.folder.selectEntry(index)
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
      }
      BlockDiagramPanel {
        Layout.fillWidth: true
        Layout.preferredWidth: 420
        Layout.minimumWidth: 330
        Layout.fillHeight: true
        info: screen.ui.preview || ({})
        showTableTab: true
        onPptCopyRequested: portExtractor.folder.copyBlockSvg()
      }
    }
    FolderBatchStatus { ui: screen.ui }
  }
}
