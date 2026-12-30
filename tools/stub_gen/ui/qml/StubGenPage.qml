import QtQuick
import QtQuick.Layouts

Item {
  id: page
  property var ui: stubGen.ui

  Backdrop { anchors.fill: parent }

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 10
    spacing: 6

    StubHeader {
      Layout.fillWidth: true
      Layout.rightMargin: 140
      ui: page.ui
      onOpenRequested: dialogs.openVerilog()
      onRunRequested: stubGen.run()
      onSaveRequested: dialogs.openSave()
    }
    StubControls {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      ui: page.ui
      onClockChosen: function (n) { stubGen.setClockName(n) }
      onResetChosen: function (n) { stubGen.setResetName(n) }
    }
    Text {
      visible: page.ui.hasFile === true
           && (page.ui.errorText || "").length > 0
      text: page.ui.errorText || ""
      color: Theme.danger
      font.pixelSize: 12
      wrapMode: Text.Wrap
      Layout.fillWidth: true
    }
    StubEmptyCard {
      visible: page.ui.hasFile !== true
      Layout.fillWidth: true
      Layout.fillHeight: true
      statusText: page.ui.statusText || ""
      errorText: page.ui.errorText || ""
      onOpenRequested: dialogs.openVerilog()
    }
    RowLayout {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      Layout.fillHeight: true
      spacing: 6
      StubPortTable {
        Layout.preferredWidth: 500
        Layout.minimumWidth: 380
        Layout.fillHeight: true
        ui: page.ui
        onModeChosen: function (port, mode) {
          stubGen.setOutputMode(port, mode)
        }
        onInputChosen: function (port, input) {
          stubGen.setOutputInput(port, input)
        }
      }
      StubPreview {
        Layout.fillWidth: true
        Layout.fillHeight: true
        codeText: page.ui.codeText || ""
        codeReady: page.ui.codeReady === true
        fileName: page.ui.fileName || ""
      }
    }
  }
  StubAppDialogs { id: dialogs }
  DropArea {
    anchors.fill: parent
    onDropped: function (drop) {
      if (drop.hasUrls && drop.urls.length > 0) {
        stubGen.openFile(drop.urls[0])
      }
    }
  }
}
