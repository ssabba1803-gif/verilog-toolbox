import QtQuick
import QtQuick.Layouts

// 4:3 블록도 미리보기 패널(단일 파일·폴더 공용). 폴더에서는 포트 표 탭 제공.
GlassPanel {
  id: panel
  property var info: ({})
  property bool showTableTab: false
  property int tab: 0  // 0 = 블록도, 1 = 포트 표
  property alias zoom: view.zoom
  signal pptCopyRequested()

  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 12
    spacing: 8
    BlockPanelHeader {
      Layout.fillWidth: true
      showTableTab: panel.showTableTab
      tab: panel.tab
      zoom: view.zoom
      onZoomStep: function (d) { view.zoomBy(d) }
      onZoomReset: view.resetZoom()
      onTabPicked: function (t) { panel.tab = t }
    }
    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Text {
        Layout.fillWidth: true
        visible: (panel.info.blockUrl || "").length > 0
        text: (panel.showTableTab && panel.info.blockModule
                ? panel.info.blockModule : "")
              + (panel.info.blockInst
                ? " · inst: " + panel.info.blockInst : "")
              + (panel.info.blockStats
                ? " · " + panel.info.blockStats : "")
        color: Theme.textBody
        font.pixelSize: 10
        elide: Text.ElideRight
      }
      PillButton {
        text: "PPT 도형 복사"
        primary: true
        highlight: true
        implicitHeight: 28
        enabled: (panel.info.blockUrl || "").length > 0
        onClicked: panel.pptCopyRequested()
      }
    }
    BlockView {
      id: view
      visible: panel.tab === 0
      Layout.fillWidth: true
      Layout.fillHeight: true
      source: panel.info.blockUrl || ""
    }
    BlockPortTable {
      visible: panel.tab === 1
      Layout.fillWidth: true
      Layout.fillHeight: true
      rows: panel.info.ports || []
    }
    Text {
      Layout.fillWidth: true
      visible: (panel.info.note || "").length > 0
      text: panel.info.note || ""
      color: Theme.success
      font.pixelSize: 11
      elide: Text.ElideRight
    }
  }
}
