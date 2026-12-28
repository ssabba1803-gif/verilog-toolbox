import QtQuick
import QtQuick.Layouts

// 4:3 LG 스타일 실시간 연결도 미리보기 + 하단 요약표 + 복사/저장 3종.
GlassPanel {
  id: view
  property var ui: ({})
  property alias zoom: preview.zoom
  signal pptxRequested()

  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 12
    spacing: 6
    RowLayout {
      Layout.fillWidth: true
      spacing: 10
      Text {
        text: view.ui.signalText || "신호"
        color: Theme.textMain
        font.pixelSize: 15
        font.bold: true
      }
      Text {
        text: "DRIVER " + (view.ui.driverCount || 0)
              + " · LOAD " + (view.ui.loadCount || 0)
              + " · TOP IN " + (view.ui.topInCount || 0)
              + " · TOP OUT " + (view.ui.topOutCount || 0)
              + " · 경유 wire " + (view.ui.wireCount || 0)
        color: Theme.textBody
        font.pixelSize: 11
      }
      Item { Layout.fillWidth: true }
      Row {
        spacing: 4
        ZoomChip { label: "−"; active: view.zoom > 0.5
          onTapped: preview.zoomBy(-0.1) }
        ZoomChip { label: Math.round(view.zoom * 100) + "%"
          wide: true; onTapped: preview.resetZoom() }
        ZoomChip { label: "+"; active: view.zoom < 3.0
          onTapped: preview.zoomBy(0.1) }
      }
      Text {
        visible: view.ui.hasTrace === true
        text: view.ui.elapsedText || ""
        color: Theme.textDim
        font.pixelSize: 11
      }
    }
    StPreviewView {
      id: preview
      Layout.fillWidth: true
      Layout.fillHeight: true
      source: view.ui.previewUrl || ""
    }
    Text {
      Layout.fillWidth: true
      visible: (view.ui.warnings || []).length > 0
      text: (view.ui.warnings || []).join("  ·  ")
      color: Theme.warn
      font.pixelSize: 11
      elide: Text.ElideRight
    }
    StTable {
      Layout.fillWidth: true
      Layout.preferredHeight: 132
      rows: view.ui.rows || []
    }
    StExportBar {
      Layout.fillWidth: true
      ui: view.ui
      onPptxRequested: view.pptxRequested()
    }
  }
}
