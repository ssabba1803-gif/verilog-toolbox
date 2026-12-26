import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
  id: page
  property var ui: portExtractor.ui
  property var steps: portExtractor.steps
  property bool settingsOpen: false

  Backdrop { anchors.fill: parent }

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 24
    spacing: 16

    RowLayout {
      Layout.fillWidth: true
      Text {
        text: "Verilog → Excel"
        color: Theme.textMain
        font.pixelSize: 18
        font.bold: true
        Layout.fillWidth: true
      }
      IconButton { glyph: "⚙"; onClicked: page.settingsOpen = true }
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
        onFileChosen: function (path) { portExtractor.startPath(path) }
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
