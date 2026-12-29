import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 왼쪽 표: 헤더 + SubTop/Algorithm/BASE/END/Define(자동)/사유 행 목록.
Rectangle {
  id: panel
  property var rows: []
  signal rowClicked(int index)

  radius: Theme.radius
  color: Theme.panel
  border.width: 1
  border.color: Theme.borderMid
  clip: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 1
    spacing: 0

    Item {
      Layout.fillWidth: true
      Layout.preferredHeight: 28
      RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 8
        anchors.rightMargin: 8
        spacing: 0
        Text { Layout.preferredWidth: 34; text: "상태"
               color: Theme.textDim; font.pixelSize: 11 }
        Text { Layout.preferredWidth: 110; text: "SubTop"
               color: Theme.textDim; font.pixelSize: 11 }
        Text { Layout.preferredWidth: 66; text: "Algorithm"
               color: Theme.textDim; font.pixelSize: 11 }
        Text { Layout.preferredWidth: 56; text: "BASE"
               color: Theme.textDim; font.pixelSize: 11 }
        Text { Layout.preferredWidth: 56; text: "END"
               color: Theme.textDim; font.pixelSize: 11 }
        Text { Layout.fillWidth: true; text: "Define (자동)"
               color: Theme.textDim; font.pixelSize: 11 }
        Item { visible: panel.width > 470; Layout.preferredWidth: 58
               height: 1 }
      }
      Rectangle {
        anchors.bottom: parent.bottom
        width: parent.width
        height: 1
        color: Theme.borderSoft
      }
    }
    ListView {
      id: list
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      model: panel.rows
      spacing: 1
      boundsBehavior: Flickable.StopAtBounds
      delegate: DemuxRow {
        width: list.width
        rowData: modelData
        onClicked: panel.rowClicked(modelData.index)
      }
    }
  }
}
