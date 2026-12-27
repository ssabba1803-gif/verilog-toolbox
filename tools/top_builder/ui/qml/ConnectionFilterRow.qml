import QtQuick
import QtQuick.Layouts

// 연결 점검 필터 줄: 전체/미연결/오류 건수 칩 + 조작 안내.
RowLayout {
  id: filterRow
  Layout.fillWidth: true
  spacing: 6
    Repeater {
      model: [
        { key: "all", label: "전체",
          count: topBuilder.ui.connectionAllCount || 0 },
        { key: "unconnected", label: "미연결",
          count: topBuilder.ui.unconnectedCount || 0 },
        { key: "error", label: "연결 오류",
          count: topBuilder.ui.checkErrorCount || 0 }
      ]
      delegate: PillButton {
        text: modelData.label + " " + modelData.count
        primary: (topBuilder.ui.checkFilter || "all") === modelData.key
        implicitHeight: 26
        onClicked: topBuilder.setCheckFilter(modelData.key)
      }
    }
    PillButton {
      visible: (topBuilder.ui.errorCount || 0) > 0
      text: "차단 오류 목록"
      implicitHeight: 26
      onClicked: topBuilder.openErrors()
    }
    Item { Layout.fillWidth: true }
  }
