import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
  id: page
  property var ui: portExtractor.ui
  property var steps: portExtractor.steps
  property var folderUi: portExtractor.folder.ui
  property bool settingsOpen: false
  readonly property bool folderCanSave: page.ui.screen === "folder" &&
      page.folderUi.selectedCount > 0 && page.folderUi.busy !== true

  Backdrop { anchors.fill: parent }

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 10
    spacing: 6
    VpeHeader {
      Layout.fillWidth: true
      Layout.rightMargin: 140
      ui: page.ui
      folderUi: page.folderUi
      canSave: page.ui.canSave === true || page.folderCanSave
      canRefresh: page.ui.canRefresh === true
      onSettingsRequested: page.settingsOpen = true
    }
    Item {
      Layout.fillWidth: true
      Layout.fillHeight: true
      DropCard {
        anchors.centerIn: parent
        width: Math.min(parent.width - 40, 720)
        height: Math.min(parent.height - 40, 420)
        visible: (page.ui.screen || "drop") === "drop"
        statusText: page.ui.statusText || ""
        errorText: page.ui.errorText || ""
        ui: page.ui
        onFolderChosen: function (path) { portExtractor.startPath(path) }
        onPathDropped: function (path) { portExtractor.dropPath(path) }
      }
      FolderScreen {
        anchors.fill: parent
        visible: page.ui.screen === "folder"
        ui: page.folderUi
      }
      ProgressScreen {
        anchors.fill: parent
        visible: (page.ui.screen || "drop") === "progress"
        ui: page.ui
        steps: page.steps
      }
      ResultScreen {
        anchors.fill: parent
        visible: (page.ui.screen || "drop") === "result"
        ui: page.ui
      }
    }
  }

  ModuleChoiceDialog { visible: page.ui.moduleChoiceOpen === true }
  SettingsDialog {
    visible: page.settingsOpen
    ui: page.ui
    onClosed: page.settingsOpen = false
  }
  Shortcut {
    sequence: "Esc"
    enabled: page.settingsOpen
    onActivated: page.settingsOpen = false
  }
}
