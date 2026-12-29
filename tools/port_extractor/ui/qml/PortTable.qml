import QtQuick
import QtQuick.Layouts

GlassPanel {
  id: table
  property var selectedRows: []
  property int activeIndex: -1
  property int expandedIndex: -1
  property string category: "all"
  property string direction: "all"
  readonly property var pm: portExtractor.portsModel
  signal selectionChanged(var rows)
  strong: true

  // 검색·필터로 모델이 바뀌면 행 번호가 달라지므로 선택·강조·펼침을 비운다.
  Connections {
    target: portExtractor.portsModel
    function onModelReset() { table.resetView() }
  }

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 12
    spacing: 8
    PortFilters {
      Layout.fillWidth: true
      visibleCount: table.pm ? table.pm.visibleCount : 0
      totalCount: table.pm ? table.pm.totalCount : 0
      abnormalCount: table.pm ? table.pm.abnormalCount : 0
      normalCount: table.pm ? table.pm.normalCount : 0
      inputCount: table.pm ? table.pm.inputCount : 0
      outputCount: table.pm ? table.pm.outputCount : 0
      inoutCount: table.pm ? table.pm.inoutCount : 0
      category: table.category
      direction: table.direction
      onSearchEdited: function (value) { portExtractor.searchPorts(value) }
      onCategoryPicked: function (c) {
        table.category = c; table.pm.setCategoryFilter(c)
      }
      onDirectionPicked: function (d) {
        table.direction = d; table.pm.setDirectionFilter(d)
      }
    }
    PortHeaderRow {}
    Rectangle { Layout.fillWidth: true; height: 1; color: Theme.borderMid }
    PortListView {
      id: portList
      Layout.fillWidth: true
      Layout.fillHeight: true
      selectedRows: table.selectedRows
      activeIndex: table.activeIndex
      expandedIndex: table.expandedIndex
      onRowToggled: function (idx) { table.toggleRow(idx) }
      onRowActivated: function (idx) { table.activateRow(idx) }
      onRowExpandToggled: function (idx) { table.toggleExpand(idx) }
      onRowCheckClicked: function (idx) { table.openCheckAt(idx) }
    }
  }

  SourceSnippetPopup { id: snippetPopup }

  function toggleRow(idx) {
    var copy = selectedRows.slice()
    var pos = copy.indexOf(idx)
    if (pos >= 0) { copy.splice(pos, 1) } else { copy.push(idx) }
    selectedRows = copy; selectionChanged(copy)
  }
  function clearSelection() {
    selectedRows = []; selectionChanged([])
  }
  function resetView() {
    clearSelection(); activeIndex = -1; expandedIndex = -1
    portExtractor.focusPort(-1)
  }
  function activateRow(idx) {
    if (activeIndex === idx) {
      activeIndex = -1; portExtractor.focusPort(-1); return
    }
    activeIndex = idx; portExtractor.focusPort(idx)
  }
  function toggleExpand(idx) {
    expandedIndex = expandedIndex === idx ? -1 : idx
  }
  function openCheckAt(idx) {
    snippetPopup.snippet = portExtractor.checkSnippet(idx)
    snippetPopup.shown = true
  }
  function openCheckBySource(src) {
    snippetPopup.snippet = portExtractor.checkSnippetForPort(src)
    snippetPopup.shown = true
  }
  function scrollToRow(idx) { portList.revealRow(idx) }
}
