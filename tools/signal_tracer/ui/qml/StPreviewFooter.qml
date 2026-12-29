import QtQuick
import QtQuick.Layouts

// 연결도 아래 요약표 + 복사/저장 바(다크 패널).
GlassPanel {
  id: footer
  property var ui: ({})
  signal pptxRequested()
  strong: true
  implicitHeight: col.implicitHeight + 18

  ColumnLayout {
    id: col
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.verticalCenter: parent.verticalCenter
    anchors.margins: 9
    spacing: 6
    StTable {
      Layout.fillWidth: true
      Layout.preferredHeight: 124
      rows: footer.ui.rows || []
    }
    StExportBar {
      Layout.fillWidth: true
      ui: footer.ui
      onPptxRequested: footer.pptxRequested()
    }
  }
}
