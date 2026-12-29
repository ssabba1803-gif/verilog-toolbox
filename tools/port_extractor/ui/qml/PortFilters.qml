import QtQuick
import QtQuick.Layouts

// 포트 표 상단: 검색 + 상태 요약(전체/정상/비정상) + 방향 필터(개수 포함).
ColumnLayout {
  id: filters
  property int visibleCount: 0
  property int totalCount: 0
  property int abnormalCount: 0
  property int normalCount: 0
  property int inputCount: 0
  property int outputCount: 0
  property int inoutCount: 0
  property string category: "all"
  property string direction: "all"
  signal searchEdited(string value)
  signal categoryPicked(string name)
  signal directionPicked(string name)

  spacing: 4

  SearchField {
    id: search
    Layout.fillWidth: true
    placeholder: "포트·net 이름 검색 (예: data, clk)"
    onEdited: function (value) { filters.searchEdited(value) }
  }
  RowLayout {
    Layout.fillWidth: true
    spacing: 4
    FilterChip { label: "전체"; count: filters.totalCount
      active: filters.category === "all"; tip: "모든 포트 표시"
      onClicked: filters.categoryPicked("all") }
    FilterChip { label: "정상"; count: filters.normalCount
      iconSource: "icons/status_ok.svg"
      active: filters.category === "normal"
      tip: "점검·경고가 없는 정상 포트만"
      onClicked: filters.categoryPicked("normal") }
    FilterChip { label: "비정상"; count: filters.abnormalCount
      iconSource: "icons/status_warn.svg"
      active: filters.category === "abnormal"
      tip: "점검·경고·폭 미확정 포트만"
      onClicked: filters.categoryPicked("abnormal") }
    Item { Layout.fillWidth: true; height: 1 }
    Text { text: "표시"; color: Theme.textDim; font.pixelSize: 12 }
    Text { text: filters.visibleCount + " / " + filters.totalCount
      color: Theme.textMain; font.pixelSize: 13; font.bold: true }
  }
  RowLayout {
    Layout.fillWidth: true
    spacing: 4
    Text { text: "방향"; color: Theme.textDim; font.pixelSize: 12
      Layout.preferredWidth: 28 }
    FilterChip { label: "전체"; count: filters.totalCount
      active: filters.direction === "all"
      tip: "모든 방향"
      onClicked: filters.directionPicked("all") }
    FilterChip { label: "input"; count: filters.inputCount
      labelColor: Theme.dirInput; active: filters.direction === "input"
      onClicked: filters.directionPicked("input") }
    FilterChip { label: "output"; count: filters.outputCount
      labelColor: Theme.dirOutput; active: filters.direction === "output"
      onClicked: filters.directionPicked("output") }
    FilterChip { label: "inout"; count: filters.inoutCount
      labelColor: Theme.dirInout; active: filters.direction === "inout"
      onClicked: filters.directionPicked("inout") }
    Item { Layout.fillWidth: true; height: 1 }
  }
}
