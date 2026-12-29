import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ColumnLayout {
  id: screen
  property var ui: ({})
  spacing: 8
  RowLayout {
    Layout.fillWidth: true
    Layout.fillHeight: true
    spacing: 12
    PortTable {
      id: table
      Layout.fillWidth: true; Layout.preferredWidth: 590
      Layout.fillHeight: true
    }
    BlockDiagramPanel {
      Layout.fillWidth: true; Layout.preferredWidth: 430
      Layout.minimumWidth: 340; Layout.fillHeight: true
      info: screen.ui
      onPptCopyRequested: portExtractor.copyBlockSvg()
    }
  }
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
  CheckListPanel {
    issues: table.pm ? table.pm.issues : []
    details: screen.ui.warningDetails || ""
    onIssueClicked: function (sourceIndex) {
      table.openCheckBySource(sourceIndex)
    }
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
}
