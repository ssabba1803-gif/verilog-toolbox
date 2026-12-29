import QtQuick
import QtQuick.Layouts

// L1 검증 판정 필터: 전체/실패/수동/미검증/통과 건수 칩.
RowLayout {
  id: filterRow
  Layout.fillWidth: true
  spacing: 6
  Repeater {
    model: [
      { key: "all", label: "전체",
        count: topBuilder.ui.verifyAllRows || 0 },
      { key: "fail", label: "실패",
        count: topBuilder.ui.verifyFailRows || 0 },
      { key: "manual", label: "수동",
        count: topBuilder.ui.verifyManualRows || 0 },
      { key: "skip", label: "미검증",
        count: topBuilder.ui.verifySkipRows || 0 },
      { key: "pass", label: "통과",
        count: topBuilder.ui.verifyPassRows || 0 }
    ]
    delegate: PillButton {
      text: modelData.label + " " + modelData.count
      primary: (topBuilder.ui.verifyFilter || "all") === modelData.key
      implicitHeight: 26
      onClicked: topBuilder.setVerifyFilter(modelData.key)
    }
  }
  Item { Layout.fillWidth: true }
}
