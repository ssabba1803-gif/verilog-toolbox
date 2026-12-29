import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 프레임리스 컴팩트 검증 결과 요약. 클릭하면 [연결 검증] 상세로 전환.
Rectangle {
  id: card
  property var ui: topBuilder.ui
  signal detailRequested()

  implicitHeight: col.implicitHeight + 12
  radius: Theme.radiusChip
  color: area.containsMouse ? "#14FFFFFF" : "#0AFFFFFF"
  border.width: 1
  border.color: Theme.borderSoft

  function tone() {
    if (card.ui.pipelineState === "running") { return Theme.accent }
    if (card.ui.pipelineState === "cancelled") { return Theme.warn }
    if ((card.ui.errorCount || 0) > 0) { return Theme.danger }
    if (card.ui.verifyRan !== true) { return Theme.textDim }
    if ((card.ui.verifyFailCount || 0) > 0) { return Theme.danger }
    if ((card.ui.verifyErrorText || "").length > 0) { return Theme.danger }
    if (card.ui.verifyOk === true) { return Theme.success }
    return Theme.warn
  }
  function headline() {
    if (card.ui.pipelineState === "running") {
      return "파이프라인 실행 중"
    }
    if (card.ui.pipelineState === "cancelled") {
      return "중단됨 (CANCELLED)"
    }
    if ((card.ui.errorCount || 0) > 0) {
      return "차단 오류 " + card.ui.errorCount
    }
    if (card.ui.verifyRan !== true) { return "L1 검증 대기" }
    return "L1 " + (card.ui.verifyBadgeShort || "")
  }
  function detail() {
    if (card.ui.pipelineState === "running") {
      return card.ui.pipelineProgressText || "실행 중"
    }
    if (card.ui.pipelineState === "cancelled") {
      return "▶를 누르면 현재 경로 엑셀을 다시 불러와 재실행합니다"
    }
    if ((card.ui.errorCount || 0) > 0) {
      return "오류를 고친 뒤 ▶ 실행을 누르세요"
    }
    if (card.ui.verifyRan !== true) {
      return "폴더를 열고 ▶를 누르면 ①~⑤ 자동 실행"
    }
    if ((card.ui.verifyErrorText || "").length > 0) {
      return card.ui.verifyErrorText
    }
    return "통과 " + (card.ui.verifyPassBits || 0)
        + "비트 · 실패 " + (card.ui.verifyFailCount || 0)
        + " · 경고 " + (card.ui.verifyWarnCount || 0)
        + " · " + (card.ui.verifyElapsedMs || 0) + " ms"
  }

  ColumnLayout {
    id: col
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.verticalCenter: parent.verticalCenter
    anchors.margins: 8
    spacing: 2
    RowLayout {
      Layout.fillWidth: true
      spacing: 6
      Rectangle {
        width: 8
        height: 8
        radius: 4
        color: card.tone()
      }
      Text {
        text: card.headline()
        color: card.tone()
        font.pixelSize: 13
        font.bold: true
      }
      Item { Layout.fillWidth: true }
      Text {
        text: "상세 ›"
        color: Theme.accent
        font.pixelSize: 11
      }
    }
    Text {
      Layout.fillWidth: true
      elide: Text.ElideRight
      text: card.detail()
      color: Theme.textBody
      font.pixelSize: 11
    }
    Text {
      visible: (card.ui.pipelineSummary || "").length > 0
      Layout.fillWidth: true
      elide: Text.ElideRight
      font.pixelSize: 10
      color: card.tone()
      text: card.ui.pipelineSummary || ""
    }
    Text {
      Layout.fillWidth: true
      elide: Text.ElideRight
      font.pixelSize: 10
      color: ((card.ui.unconnectedCount || 0)
              + (card.ui.checkErrorCount || 0)) > 0
             ? Theme.warn : Theme.textDim
      text: "연결 점검 — 미연결 " + (card.ui.unconnectedCount || 0)
            + " · 연결 오류 " + (card.ui.checkErrorCount || 0)
    }
  }
  MouseArea {
    id: area
    anchors.fill: parent
    hoverEnabled: true
    cursorShape: Qt.PointingHandCursor
    onClicked: card.detailRequested()
  }
}
