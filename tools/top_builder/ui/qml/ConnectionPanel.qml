import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Top Builder의 연결 점검 패널: 미연결·오류 행만 모아 인라인 수정한다.
GlassPanel {
  id: panel
  strong: true
  signal saveRequested()

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 12
    spacing: 6
    ConnectionHeader {
      Layout.fillWidth: true
      onSaveRequested: panel.saveRequested()
    }
    ConnectionFilterRow { Layout.fillWidth: true }
    ListView {
      id: issueList
      Layout.fillWidth: true
      Layout.fillHeight: true
      visible: (topBuilder.ui.connectionItems || []).length > 0
      clip: true
      spacing: 6
      model: topBuilder.ui.connectionItems || []
      delegate: ConnectionRow {}
      ScrollBar.vertical: ScrollBar {}
    }
    Text {
      visible: (topBuilder.ui.connectionItems || []).length === 0
      Layout.fillWidth: true
      Layout.fillHeight: true
      horizontalAlignment: Text.AlignHCenter
      verticalAlignment: Text.AlignVCenter
      wrapMode: Text.WordWrap
      font.pixelSize: 12
      color: topBuilder.ui.connectionClean === true ? Theme.success
                                                    : Theme.textDim
      text: topBuilder.ui.connectionClean === true
            ? "✔ 미연결·잘못된 연결이 없습니다.\n"
              + "미리보기의 [저장 전 확인] 탭에서 요약을 볼 수 있습니다."
            : "이 필터에 표시할 연결 점검 항목이 없습니다.\n"
              + "다른 필터를 누르거나 폴더를 열어 보세요."
    }
  }
}
