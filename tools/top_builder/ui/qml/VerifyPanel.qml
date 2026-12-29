import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// L1 정적 왕복 검증 결과 패널: 요약·필터·결과 목록·행 클릭 상세.
ColumnLayout {
  id: panel
  property var selected: null
  signal reportRequested()
  Layout.fillWidth: true
  Layout.fillHeight: true
  spacing: 6
  VerifyHeader {
    Layout.fillWidth: true
    onReportRequested: panel.reportRequested()
  }
  VerifyL2Bar { Layout.fillWidth: true }
  VerifyFilterRow { Layout.fillWidth: true }
  ListView {
    id: list
    Layout.fillWidth: true
    Layout.fillHeight: true
    clip: true
    spacing: 5
    model: topBuilder.ui.verifyItems || []
    delegate: VerifyRow {
      onPicked: panel.selected = entry
    }
    ScrollBar.vertical: ScrollBar {}
  }
  Text {
    visible: (topBuilder.ui.verifyItems || []).length === 0
    Layout.fillWidth: true
    Layout.fillHeight: true
    horizontalAlignment: Text.AlignHCenter
    verticalAlignment: Text.AlignVCenter
    wrapMode: Text.WordWrap
    font.pixelSize: 12
    color: Theme.textDim
    text: topBuilder.ui.verifyRan === true
          ? "이 필터에 표시할 L1 검증 행이 없습니다."
          : "폴더를 열고 [검증만 다시]를 누르거나 생성을 거치면 "
            + "L1 정적 왕복 검증 결과가 표시됩니다."
  }
  VerifyDetail { entry: panel.selected }
}
