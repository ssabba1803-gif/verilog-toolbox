import QtQuick
import QtQuick.Layouts

// 흰 4:3 연결도 캔버스(테두리·헤더 없음) + 요약표 + 복사/저장.
ColumnLayout {
  id: view
  property var ui: ({})
  property alias zoom: preview.zoom
  signal pptxRequested()

  spacing: 8
  Rectangle {
    id: canvas
    Layout.fillWidth: true
    Layout.fillHeight: true
    radius: Theme.radius
    color: "#FFFFFF"
    clip: true
    StPreviewView {
      id: preview
      anchors.fill: parent
      source: view.ui.previewUrl || ""
    }
    CanvasCopyButton {
      id: copyBtn
      anchors.right: parent.right
      anchors.top: parent.top
      anchors.margins: 12
      enabled: view.ui.hasTrace === true
      onClicked: signalTracer.copySvg()
    }
    Row {
      visible: view.ui.hasTrace === true
      anchors.left: parent.left
      anchors.bottom: parent.bottom
      anchors.margins: 12
      spacing: 4
      ZoomChip { label: "−"; tip: "축소"; active: view.zoom > 0.5
        onTapped: preview.zoomBy(-0.1) }
      ZoomChip { label: Math.round(view.zoom * 100) + "%"; wide: true
        tip: "100%로 되돌리기"; onTapped: preview.resetZoom() }
      ZoomChip { label: "+"; tip: "확대"; active: view.zoom < 3.0
        onTapped: preview.zoomBy(0.1) }
      Text {
        anchors.verticalCenter: parent.verticalCenter
        leftPadding: 6
        text: view.ui.elapsedText || ""
        color: "#64748B"
        font.pixelSize: 10
      }
    }
  }
  Text {
    Layout.fillWidth: true
    visible: (view.ui.warnings || []).length > 0
    text: (view.ui.warnings || []).join("  ·  ")
    color: Theme.warn
    font.pixelSize: 11
    elide: Text.ElideRight
  }
  StPreviewFooter {
    Layout.fillWidth: true
    Layout.preferredHeight: implicitHeight
    ui: view.ui
    onPptxRequested: view.pptxRequested()
  }
}
