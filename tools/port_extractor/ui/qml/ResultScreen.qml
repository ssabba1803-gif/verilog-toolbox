import QtQuick
import QtQuick.Layouts

ColumnLayout {
  id: screen
  property var ui: ({})
  property bool headerOn: true
  property int selectedCount: 0
  spacing: 10
  RowLayout {
    Layout.fillWidth: true
    spacing: 12
    Text {
      text: screen.ui.moduleLabel || "결과"
      color: Theme.textMain; font.pixelSize: 20; font.bold: true
      Layout.fillWidth: true
    }
    StatusBadge {
      visible: (screen.ui.warningText || "").length > 0
      kind: "warning"; label: screen.ui.warningText || ""
    }
    StatusBadge {
      visible: (screen.ui.errorText || "").length > 0
      kind: "error"; label: "오류"
    }
  }
  Text {
    visible: screen.ui.saved === true
    Layout.fillWidth: true
    text: "저장됨: " + (screen.ui.excelPath || "")
          + "  ·  바뀌었으면 [Excel 다시 저장]으로 갱신"
    color: Theme.textDim; font.pixelSize: 12; elide: Text.ElideMiddle
  }
  RowLayout {
    Layout.fillWidth: true
    Layout.fillHeight: true
    spacing: 12
    PortTable {
      id: table
      Layout.fillWidth: true; Layout.preferredWidth: 590
      Layout.fillHeight: true
      onSelectionChanged: function (rows) {
        screen.selectedCount = rows.length
        portExtractor.selectRows(rows)
      }
    }
    BlockDiagramPanel {
      Layout.fillWidth: true; Layout.preferredWidth: 430
      Layout.minimumWidth: 340; Layout.fillHeight: true
      info: screen.ui
      onPptCopyRequested: portExtractor.copyBlockSvg()
    }
  }
  SaveFolderBar { Layout.fillWidth: true; ui: screen.ui }
  ResultActions {
    Layout.fillWidth: true
    ui: screen.ui; headerOn: screen.headerOn
    selectedCount: screen.selectedCount
    onHeaderToggled: function (v) { screen.headerOn = v }
    onCopyAll: {
      table.clearSelection()
      portExtractor.copyRows(screen.headerOn)
    }
    onCopySelected: portExtractor.copyRows(screen.headerOn)
  }
  Text {
    visible: (screen.ui.copyNote || "").length > 0
    Layout.fillWidth: true
    text: screen.ui.copyNote || ""
    color: Theme.success; font.pixelSize: 12; elide: Text.ElideRight
  }
  Text {
    Layout.fillWidth: true; Layout.maximumHeight: 140
    visible: (screen.ui.warningDetails || "").length > 0
    text: screen.ui.warningDetails || ""
    color: Theme.warn; font.pixelSize: 12; wrapMode: Text.Wrap
  }
  Text {
    visible: (screen.ui.errorText || "").length > 0
    Layout.fillWidth: true
    text: screen.ui.errorText || ""
    color: Theme.danger; font.pixelSize: 13; wrapMode: Text.Wrap
  }
}
