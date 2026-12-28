import QtQuick
import QtQuick.Layouts

// 블록도 패널 헤더: 제목 · 확대/축소 칩 · 블록도/포트 표 탭.
RowLayout {
  id: head
  property bool showTableTab: false
  property int tab: 0
  property real zoom: 1.0
  signal zoomStep(real delta)
  signal zoomReset()
  signal tabPicked(int tab)

  spacing: 6
  Text {
    text: head.showTableTab ? "미리보기 (4:3)" : "블록도 미리보기 (4:3)"
    color: Theme.textMain
    font.pixelSize: 15
    font.bold: true
  }
  VpeZoomChip { label: "−"; active: head.zoom > 0.5
    onTapped: head.zoomStep(-0.1) }
  VpeZoomChip { label: Math.round(head.zoom * 100) + "%"; wide: true
    onTapped: head.zoomReset() }
  VpeZoomChip { label: "+"; active: head.zoom < 3.0
    onTapped: head.zoomStep(0.1) }
  Item { Layout.fillWidth: true }
  Row {
    visible: head.showTableTab
    spacing: 4
    BlockTabChip { label: "블록도"; active: head.tab === 0
      onTapped: head.tabPicked(0) }
    BlockTabChip { label: "포트 표"; active: head.tab === 1
      onTapped: head.tabPicked(1) }
  }
}
