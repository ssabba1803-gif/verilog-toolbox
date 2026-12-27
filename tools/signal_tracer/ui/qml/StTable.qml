import QtQuick
import QtQuick.Layouts

// 하단 요약표: 구분 · 인스턴스/계층 · 포트명(슬라이스) · 파일:줄 · 비고.
Item {
  id: table
  property var rows: []

  implicitHeight: 132

  ColumnLayout {
    anchors.fill: parent
    spacing: 2
    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      StHeadCell {
        text: "구분"
        Layout.preferredWidth: 64
      }
      StHeadCell {
        text: "인스턴스 / 계층"
        Layout.fillWidth: true
      }
      StHeadCell {
        text: "포트명 (슬라이스)"
        Layout.preferredWidth: 170
      }
      StHeadCell {
        text: "파일 : 줄"
        Layout.preferredWidth: 140
      }
      StHeadCell {
        text: "비고"
        Layout.preferredWidth: 100
      }
    }
    Rectangle {
      Layout.fillWidth: true
      height: 1
      color: "#30FFFFFF"
    }
    ListView {
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      model: table.rows
      spacing: 2
      delegate: StRow {
        width: ListView.view.width
        rowData: modelData
        alt: index % 2 === 0
      }
    }
  }
}
