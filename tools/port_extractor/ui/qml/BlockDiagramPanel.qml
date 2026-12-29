import QtQuick

// 4:3 블록도 흰 캔버스(단일 파일·폴더 공용). 테두리·헤더 없이 크게 띄우고
// 화면 맞춤·복사 아이콘·확대 칩·(폴더) 탭만 캔버스 위에 떠 있다.
Rectangle {
  id: panel
  property var info: ({})
  property bool showTableTab: false
  property int tab: 0  // 0 = 블록도, 1 = 포트 표
  property alias zoom: view.zoom
  readonly property bool hasBlock: (info.blockUrl || "").length > 0
  signal pptCopyRequested()

  color: "#FFFFFF"
  radius: Theme.radius

  BlockView {
    id: view
    anchors.fill: parent
    visible: panel.tab === 0
    source: panel.info.blockUrl || ""
    resetKey: panel.info.blockKey || ""
  }
  BlockPortTable {
    visible: panel.tab === 1
    anchors.fill: parent
    anchors.margins: 14
    anchors.topMargin: panel.showTableTab ? 46 : 14
    rows: panel.info.ports || []
  }
  Row {
    visible: panel.showTableTab
    anchors.left: parent.left
    anchors.top: parent.top
    anchors.margins: 12
    spacing: 4
    BlockTabChip { label: "블록도"; active: panel.tab === 0
      onTapped: panel.tab = 0 }
    BlockTabChip { label: "포트 표"; active: panel.tab === 1
      onTapped: panel.tab = 1 }
  }
  Row {
    anchors.right: parent.right
    anchors.top: parent.top
    anchors.margins: 12
    spacing: 6
    CanvasFitButton {
      visible: panel.tab === 0 && panel.hasBlock
      tip: "화면 맞춤 (Fit · 100%)"
      onClicked: view.fitZoom()
    }
    CanvasCopyButton {
      enabled: panel.hasBlock && panel.tab === 0
      onClicked: panel.pptCopyRequested()
    }
  }
  Row {
    visible: panel.tab === 0 && panel.hasBlock
    anchors.left: parent.left
    anchors.bottom: parent.bottom
    anchors.margins: 12
    spacing: 4
    VpeZoomChip { label: "−"; tip: "축소"; active: view.zoom > 0.5
      onTapped: view.zoomBy(-0.1) }
    VpeZoomChip { label: Math.round(view.zoom * 100) + "%"; wide: true
      tip: "화면 맞춤 · 100%로 되돌리기"; onTapped: view.resetZoom() }
    VpeZoomChip { label: "+"; tip: "확대"; active: view.zoom < 3.0
      onTapped: view.zoomBy(0.1) }
  }
  Text {
    visible: panel.tab === 0 && (panel.info.note || "").length > 0
    anchors.right: parent.right
    anchors.bottom: parent.bottom
    anchors.rightMargin: 14
    anchors.bottomMargin: 14
    width: Math.max(0, parent.width - 210)
    horizontalAlignment: Text.AlignRight
    text: panel.info.note || ""
    color: "#475569"
    font.pixelSize: 11
    elide: Text.ElideRight
  }
}
