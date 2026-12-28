import QtQuick
import QtQuick.Layouts

GlassPanel {
  id: table
  property var selectedRows: []
  signal selectionChanged(var rows)
  strong: true

  // 검색·모듈 전환으로 모델이 바뀌면 행 번호가 달라지므로 선택을 비운다.
  Connections {
    target: portExtractor.portsModel
    function onModelReset() {
      table.selectedRows = []
      table.selectionChanged([])
    }
  }

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 12
    spacing: 8

    SearchField {
      Layout.fillWidth: true
      onEdited: function (value) { portExtractor.searchPorts(value) }
      Keys.onEscapePressed: text = ""
    }
    RowLayout {
      Layout.fillWidth: true
      spacing: 6
      Item { Layout.preferredWidth: 18; height: 1 }
      Text { text: "Direction"; color: Theme.textDim; font.pixelSize: 11
             elide: Text.ElideRight; Layout.preferredWidth: 60 }
      Text { text: "Bit Depth"; color: Theme.textDim; font.pixelSize: 11
             elide: Text.ElideRight; Layout.preferredWidth: 52 }
      Text { text: "Signal Name"; color: Theme.textDim; font.pixelSize: 11
             elide: Text.ElideRight; Layout.fillWidth: true }
      Text { text: "Top Net Name"; color: Theme.textDim; font.pixelSize: 11
             elide: Text.ElideRight; Layout.preferredWidth: 88 }
      Text { text: "Top Type"; color: Theme.textDim; font.pixelSize: 11
             elide: Text.ElideRight; Layout.preferredWidth: 52 }
      Text { text: "Connected To"; color: Theme.textDim; font.pixelSize: 11
             elide: Text.ElideRight; Layout.preferredWidth: 82 }
      Text { text: "점검"; color: Theme.textDim; font.pixelSize: 11
             elide: Text.ElideRight; Layout.preferredWidth: 190 }
      Item { Layout.preferredWidth: 16; height: 1 }
    }
    ListView {
      id: list
      visible: count > 0
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      model: portExtractor.portsModel
      spacing: 2
      delegate: PortRow {
        width: list.width
        selected: table.selectedRows.indexOf(index) >= 0
        onToggled: table.toggleRow(index)
      }
    }
    Text {
      visible: list.count === 0
      Layout.fillWidth: true
      Layout.fillHeight: true
      horizontalAlignment: Text.AlignHCenter
      verticalAlignment: Text.AlignVCenter
      text: "표시할 포트가 없습니다 — 검색어를 바꾸거나 다른 파일을 여세요"
      color: Theme.textDim
      font.pixelSize: 13
      wrapMode: Text.Wrap
    }
  }

  function toggleRow(idx) {
    var copy = selectedRows.slice()
    var pos = copy.indexOf(idx)
    if (pos >= 0) { copy.splice(pos, 1) } else { copy.push(idx) }
    selectedRows = copy
    selectionChanged(copy)
  }

  function clearSelection() {
    selectedRows = []
    selectionChanged([])
  }
}
