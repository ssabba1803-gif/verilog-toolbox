import QtQuick
import QtQuick.Layouts

Item {
  id: page
  property var ui: signalTracer.ui
  property var load: signalTracer.load

  Component.onCompleted: signalTracer.autoUseHierarchyCache()
  Connections {
    target: hierExtractor
    function onUiChanged() { signalTracer.autoUseHierarchyCache() }
  }

  Backdrop { anchors.fill: parent }
  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 18
    spacing: 8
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
      visible: page.ui.hasGraph === true
      Layout.fillWidth: true
      ui: page.ui
    }
    StPreview {
      visible: page.ui.hasGraph === true
      Layout.fillWidth: true
      Layout.fillHeight: true
      ui: page.ui
      onPptxRequested: dialogs.savePptx()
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
