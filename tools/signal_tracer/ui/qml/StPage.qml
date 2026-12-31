import QtQuick
import QtQuick.Layouts

Item {
  id: page
  property var ui: signalTracer.ui
  property var load: signalTracer.load
  property bool codeOpen: false
  property real codeW: 0
  property real codeH: 0
  // 셸(ToolHost)이 받아 Hier Tree 화면으로 되돌린다.
  signal navigateRequested(string toolId)
  // --popup 단일 도구 창에서는 [← Hier Tree] 버튼을 숨긴다.
  readonly property bool inPopup: (typeof popupMode !== "undefined")
                                  && popupMode === true

  function clampCode() {
    const maxW = stage.width - 8
    const minW = Math.min(480, maxW)
    const minH = Math.min(300, stage.height)
    page.codeW = Math.max(minW, Math.min(maxW, page.codeW))
    page.codeH = Math.max(minH, Math.min(stage.height, page.codeH))
  }
  function toggleCode() {
    if (!page.codeOpen && page.codeW <= 0) {
      page.codeW = Math.min(1280, Math.max(480, stage.width * 0.94))
      page.codeH = stage.height
    }
    page.codeOpen = !page.codeOpen
    if (page.codeOpen) {
      page.clampCode()
      signalTracer.ensureCodeView()
    }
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
      showBack: !page.inPopup
      onBackRequested: page.navigateRequested("hierarchy_extractor")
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
      id: stage
      objectName: "stStage"
      visible: page.ui.hasGraph === true
      Layout.fillWidth: true
      Layout.fillHeight: true
      onWidthChanged: if (page.codeOpen) { page.clampCode() }
      onHeightChanged: if (page.codeOpen) { page.clampCode() }
      StPreview {
        anchors.fill: parent
        ui: page.ui
        onPptxRequested: dialogs.savePptx()
      }
      StCodePicker {
        visible: page.codeOpen
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        width: page.codeW
        height: page.codeH
        view: signalTracer.codeView
        onCloseRequested: page.codeOpen = false
        onResized: function (w, h) {
          page.codeW = w
          page.codeH = h
          page.clampCode()
        }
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
