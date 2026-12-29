import QtQuick
import QtQuick.Layouts

Item {
  id: page
  property var ui: signalTracer.ui
  property var load: signalTracer.load
  property bool codeOpen: false
  function toggleCode() {
    page.codeOpen = !page.codeOpen
    if (page.codeOpen) { signalTracer.ensureCodeView() }
  }

  Component.onCompleted: signalTracer.autoUseHierarchyCache()
  Connections {
    target: hierExtractor
    function onUiChanged() { signalTracer.autoUseHierarchyCache() }
  }

  Backdrop { anchors.fill: parent }
  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 10
    spacing: 6
    StHeader {
      Layout.fillWidth: true
      Layout.rightMargin: 140
      ui: page.ui
      onCacheRequested: signalTracer.useHierarchyCache()
      onFolderRequested: dialogs.openFolder()
    }
    StLoadPanel {
      Layout.fillWidth: true
      load: page.load
      onCancelRequested: signalTracer.cancelLoad()
    }
    StEmptyCard {
      visible: page.ui.hasGraph !== true
      Layout.fillWidth: true
      Layout.fillHeight: true
      ui: page.ui
      onCacheRequested: signalTracer.useHierarchyCache()
      onFolderRequested: dialogs.openFolder()
    }
    StSearchBar {
      id: searchBar
      visible: page.ui.hasGraph === true
      Layout.fillWidth: true
      ui: page.ui
      pickerOpen: page.codeOpen
      onTogglePicker: page.toggleCode()
    }
    Item {
      visible: page.ui.hasGraph === true
      Layout.fillWidth: true
      Layout.fillHeight: true
      StPreview {
        anchors.fill: parent
        ui: page.ui
        onPptxRequested: dialogs.savePptx()
      }
      StCodePicker {
        visible: page.codeOpen
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        width: Math.min(820, parent.width * 0.77)
        view: signalTracer.codeView
        onCloseRequested: page.codeOpen = false
      }
    }
  }
  StAppDialogs { id: dialogs }
  DropArea {
    anchors.fill: parent
    onDropped: function (drop) {
      if (!drop.hasUrls || drop.urls.length === 0) { return }
      signalTracer.openFolder(drop.urls[0])
    }
  }
}
