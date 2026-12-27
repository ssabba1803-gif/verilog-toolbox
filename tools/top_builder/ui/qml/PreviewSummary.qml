import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 저장 전 확인 탭: 요약 칩 + 3단 오류 가이드 + 경고 + Excel 수정 미리보기.
ColumnLayout {
  id: summary
  signal editSaveRequested()
  Layout.fillWidth: true
  Layout.fillHeight: true
  spacing: 8

  Text {
    text: "저장 전 확인 — 파일을 저장하기 전에 결과를 먼저 확인하세요"
    color: Theme.textMain
    font.pixelSize: 14
    font.bold: true
    Layout.fillWidth: true
  }
  PreviewSummaryChips { Layout.fillWidth: true }
  Text {
    text: "차단 오류 = 미연결 + 연결 오류(폭 불일치·구동 충돌 등) — .v 저장을 막는 건수"
    color: Theme.textDim
    font.pixelSize: 10
    wrapMode: Text.WordWrap
    Layout.fillWidth: true
  }
  Text {
    visible: (topBuilder.ui.errorCount || 0) === 0
    text: "✔ 저장 전 차단 오류 0건 — [.v 저장]으로 진행할 수 있습니다."
    color: Theme.success
    font.pixelSize: 12
    Layout.fillWidth: true
  }
  Text {
    visible: (topBuilder.ui.errorCount || 0) > 0
    text: "⛔ 차단 오류 " + (topBuilder.ui.errorCount || 0)
          + "건 — .v 저장이 차단됩니다. 아래 3단 가이드와 [연결 점검]에서 "
          + "Top Net Name / Top Type을 바로 고치세요."
    color: Theme.danger
    font.pixelSize: 12
    font.bold: true
    wrapMode: Text.WordWrap
    Layout.fillWidth: true
  }
  ListView {
    visible: (topBuilder.ui.errorCount || 0) > 0
    Layout.fillWidth: true
    Layout.preferredHeight: Math.min(210,
        (topBuilder.ui.errorCount || 0) * 88 + 8)
    clip: true
    spacing: 6
    model: topBuilder.ui.errors || []
    delegate: ErrorItem {}
    ScrollBar.vertical: ScrollBar {}
  }
  Text {
    visible: (topBuilder.ui.warningCount || 0) > 0
    text: "▲ 클럭/리셋 참고 경고 " + (topBuilder.ui.warningCount || 0)
          + "건 (합성·CDC 검사 아님 — 저장을 막지 않습니다)"
    color: Theme.warn
    font.pixelSize: 11
    wrapMode: Text.WordWrap
    Layout.fillWidth: true
  }
  EditExcelPreview {
    Layout.fillWidth: true
    onEditSaveRequested: summary.editSaveRequested()
  }
  Item { Layout.fillHeight: true }
}
