import QtQuick
import QtQuick.Layouts

// 포트 표 상단: 검색 + 요약 필터(전체/연접/점검/정상) + 방향 필터.
ColumnLayout {
  id: filters
  property int visibleCount: 0
  property int totalCount: 0
  property int concatCount: 0
  property int checkCount: 0
  property int normalCount: 0
  property string category: "all"
  property string direction: "all"
  signal searchEdited(string value)
  signal categoryPicked(string name)
  signal directionPicked(string name)

  spacing: 6

  SearchField {
    id: search
    Layout.fillWidth: true
    placeholder: "포트·net 이름 검색 (예: data, clk)"
    onEdited: function (value) { filters.searchEdited(value) }
  }
  RowLayout {
    Layout.fillWidth: true
    spacing: 6
    FilterChip { label: "전체"; count: filters.totalCount
      active: filters.category === "all"; tip: "모든 포트 표시"
      onClicked: filters.categoryPicked("all") }
    FilterChip { label: "연접"; count: filters.concatCount
      dotColor: Theme.dirInput; active: filters.category === "concat"
      tip: "Top Type이 concat인 포트만"
      onClicked: filters.categoryPicked("concat") }
    FilterChip { label: "점검"; count: filters.checkCount
      dotColor: Theme.warn; active: filters.category === "check"
      tip: "점검 문구·폭 경고가 있는 포트만"
      onClicked: filters.categoryPicked("check") }
    FilterChip { label: "정상"; count: filters.normalCount
      dotColor: Theme.success; active: filters.category === "normal"
      tip: "점검·연접이 아닌 일반 포트만"
      onClicked: filters.categoryPicked("normal") }
    Item { Layout.fillWidth: true; height: 1 }
    Text { text: "표시"; color: Theme.textDim; font.pixelSize: 12 }
    Text { text: filters.visibleCount + " / " + filters.totalCount
      color: Theme.textMain; font.pixelSize: 13; font.bold: true }
  }
  RowLayout {
    Layout.fillWidth: true
    spacing: 6
    Text { text: "방향"; color: Theme.textDim; font.pixelSize: 12
      Layout.preferredWidth: 28 }
    FilterChip { label: "전체"; active: filters.direction === "all"
      onClicked: filters.directionPicked("all") }
    FilterChip { label: "input"; dotColor: Theme.dirInput
      active: filters.direction === "input"
      onClicked: filters.directionPicked("input") }
    FilterChip { label: "output"; dotColor: Theme.dirOutput
      active: filters.direction === "output"
      onClicked: filters.directionPicked("output") }
    FilterChip { label: "inout"; dotColor: Theme.dirInout
      active: filters.direction === "inout"
      onClicked: filters.directionPicked("inout") }
    Item { Layout.fillWidth: true; height: 1 }
  }
}
