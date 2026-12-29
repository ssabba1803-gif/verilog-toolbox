import QtQuick
import QtQuick.Controls

// 포트 행 목록(고정 헤더 아래 스크롤 영역) + 빈 상태 문구.
Item {
  id: view
  property var selectedRows: []
  property int activeIndex: -1
  property int expandedIndex: -1
  signal rowToggled(int idx)
  signal rowActivated(int idx)
  signal rowExpandToggled(int idx)
  signal rowCheckClicked(int idx)

  function revealRow(idx) {
    list.positionViewAtIndex(idx, ListView.Beginning)
  }

  ListView {
    id: list
    anchors.fill: parent
    visible: count > 0
    clip: true
    spacing: 2
    model: portExtractor.portsModel
    boundsBehavior: Flickable.StopAtBounds
    ScrollBar.vertical: ScrollBar {
      policy: ScrollBar.AsNeeded
      width: 9
      contentItem: Rectangle { implicitWidth: 6; radius: 3
        color: Theme.borderTop }
      background: Rectangle { implicitWidth: 9; color: "transparent" }
    }
    delegate: PortRow {
      width: list.width
      selected: view.selectedRows.indexOf(index) >= 0
      active: view.activeIndex === index
      expanded: view.expandedIndex === index
      onToggled: view.rowToggled(index)
      onActivated: view.rowActivated(index)
      onExpandToggled: view.rowExpandToggled(index)
      onCheckClicked: view.rowCheckClicked(index)
    }
  }
  Text {
    anchors.centerIn: parent
    width: parent.width - 24
    visible: list.count === 0
    horizontalAlignment: Text.AlignHCenter
    text: "표시할 포트가 없습니다 — 검색어나 필터를 바꿔 보세요"
    color: Theme.textDim; font.pixelSize: 13; wrapMode: Text.Wrap
  }
}
