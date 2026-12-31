import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 결과 화면: 왼쪽 = 연결된 모듈, 오른쪽 = de / APB(PSEL) 연결도(위),
// 하단 = 생성 차단 사유·로그(기본 130px 고정, 경계 드래그, 내부 스크롤).
SplitView {
  id: space
  orientation: Qt.Vertical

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
    spacing: 6
    ColumnLayout {
      Layout.preferredWidth: 268
      Layout.minimumWidth: 220
      Layout.maximumWidth: 320
      Layout.fillHeight: true
      spacing: 5
      ConnectedModulesPanel {
        Layout.fillWidth: true
        Layout.fillHeight: true
      }
    }
    DiagramPanel {
      Layout.fillWidth: true
      Layout.fillHeight: true
      onPptCopyRequested: topBuilder.copyDiagramSvg()
    }
  }
  Item {
    SplitView.preferredHeight: 130
    SplitView.minimumHeight: 60
    clip: true
    BottomLog { anchors.fill: parent }
  }
}
