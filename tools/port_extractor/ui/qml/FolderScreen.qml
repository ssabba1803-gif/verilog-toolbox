import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 폴더 일괄 추출 미리보기: 왼쪽 파일 목록 + 오른쪽 4:3 블록도 / 포트 표,
// 아래 일괄 저장 진행·오류 뷰(기본 130px 고정·경계 드래그·내부 스크롤).
Item {
  id: screen
  property var ui: ({})

  SplitView {
    anchors.fill: parent
    orientation: Qt.Vertical
    // SplitView가 핸들 호버 시 Qt.SplitVCursor를 자동으로 씌운다.
    handle: Rectangle {
      implicitHeight: 8
      radius: 4
      color: SplitHandle.pressed ? Theme.accentPressed
          : (SplitHandle.hovered ? Theme.accent : "#2F3346")
      Rectangle {
        anchors.centerIn: parent
        width: 44
        height: 3
        radius: 1.5
        color: SplitHandle.pressed || SplitHandle.hovered
            ? Theme.accentDark : "#6B7280"
      }
    }
    ColumnLayout {
      SplitView.fillHeight: true
      SplitView.minimumHeight: 180
      spacing: 5
      FolderHeader { ui: screen.ui }
      RowLayout {
        Layout.fillWidth: true
        Layout.fillHeight: true
        spacing: 8
        ColumnLayout {
          Layout.fillWidth: true
          Layout.preferredWidth: 500
          Layout.fillHeight: true
          spacing: 4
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
            visible: list.count === 0 &&
                     (screen.ui.errorText || "").length === 0
            Layout.fillWidth: true
            text: "이 폴더에 .v/.sv 파일이 없습니다."
            color: Theme.textDim
            font.pixelSize: 13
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
    }
    Item {
      SplitView.preferredHeight: 130
      SplitView.minimumHeight: 60
      clip: true
      ScrollView {
        id: statusScroll
        anchors.fill: parent
        contentWidth: availableWidth
        ScrollBar.vertical.policy: ScrollBar.AsNeeded
        FolderBatchStatus {
          width: statusScroll.availableWidth
          ui: screen.ui
        }
      }
    }
  }
}
