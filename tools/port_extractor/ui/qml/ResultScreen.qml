import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 결과 화면: 포트 표·블록도(위) + 점검/오류 뷰(아래, 기본 130px 고정·경계 드래그·내부 스크롤).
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
    RowLayout {
      SplitView.fillHeight: true
      SplitView.minimumHeight: 180
      spacing: 8
      PortTable {
        id: table
        Layout.fillWidth: true; Layout.preferredWidth: 560
        Layout.fillHeight: true
      }
      BlockDiagramPanel {
        Layout.fillWidth: true; Layout.preferredWidth: 480
        Layout.minimumWidth: 360; Layout.fillHeight: true
        info: screen.ui
        onPptCopyRequested: portExtractor.copyBlockSvg()
      }
    }
    Item {
      SplitView.preferredHeight: 130
      SplitView.minimumHeight: 60
      clip: true
      ScrollView {
        id: scroll
        anchors.fill: parent
        contentWidth: availableWidth
        ScrollBar.vertical.policy: ScrollBar.AsNeeded
        ColumnLayout {
          width: scroll.availableWidth
          spacing: 4
          Text {
            id: savedText
            visible: screen.ui.saved === true &&
                     (screen.ui.excelPath || "").length > 0
            Layout.fillWidth: true
            text: "저장됨: " + (screen.ui.excelPath || "") + "  ·  클릭하면 열기"
            color: Theme.textDim; font.pixelSize: 11
            elide: Text.ElideMiddle
            MouseArea {
              id: savedArea
              anchors.fill: parent
              hoverEnabled: true
              cursorShape: Qt.PointingHandCursor
              onClicked: portExtractor.openPath("excel")
            }
            ToolTip.visible: savedArea.containsMouse
            ToolTip.delay: 350
            ToolTip.text: screen.ui.excelPath || ""
          }
          RowLayout {
            visible: (screen.ui.errorText || "").length > 0
            Layout.fillWidth: true
            spacing: 8
            StatusBadge { kind: "error"; label: "오류" }
            Text {
              Layout.fillWidth: true
              text: screen.ui.errorText || ""
              color: Theme.danger; font.pixelSize: 13; wrapMode: Text.Wrap
            }
          }
          CheckListPanel {
            Layout.fillWidth: true
            issues: table.pm ? table.pm.issues : []
            details: screen.ui.warningDetails || ""
            onIssueClicked: function (sourceIndex) {
              table.openCheckBySource(sourceIndex)
            }
          }
        }
      }
    }
  }
}
