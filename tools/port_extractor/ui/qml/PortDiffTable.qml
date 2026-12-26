import QtQuick
import QtQuick.Layouts

ColumnLayout {
  id: table
  spacing: 4

  RowLayout {
    Layout.fillWidth: true
    spacing: 8
    Text { text: " "; Layout.preferredWidth: 16 }
    Text {
      text: "변경"
      color: Theme.textDim
      font.pixelSize: 11
      Layout.preferredWidth: 64
    }
    Text {
      text: "모듈"
      color: Theme.textDim
      font.pixelSize: 11
      Layout.preferredWidth: 90
    }
    Text {
      text: "포트"
      color: Theme.textDim
      font.pixelSize: 11
      Layout.fillWidth: true
    }
    Text {
      text: "이전"
      color: Theme.textDim
      font.pixelSize: 11
      Layout.preferredWidth: 110
    }
    Text {
      text: "이후"
      color: Theme.textDim
      font.pixelSize: 11
      Layout.preferredWidth: 110
    }
  }

  ListView {
    id: list
    visible: count > 0
    Layout.fillWidth: true
    Layout.fillHeight: true
    clip: true
    spacing: 2
    model: portDiffer.ui.diffRows || []
    delegate: DiffRow {}
  }
  Text {
    visible: list.count === 0 && portDiffer.ui.diffDone === true
    text: "차이 없음 — 두 파일의 최상위 모듈 포트가 같습니다."
    color: Theme.textDim
    font.pixelSize: 12
    horizontalAlignment: Text.AlignHCenter
    Layout.fillWidth: true
    Layout.fillHeight: true
  }
  Text {
    visible: list.count === 0 && portDiffer.ui.diffDone !== true
    text: "이전 .v와 새 .v를 고른 뒤 [비교 실행]을 누르세요. "
          + "추가(+) · 삭제(-) · 폭 변경(~) · 방향 변경(!) 포트만 표시합니다."
    color: Theme.textDim
    font.pixelSize: 12
    wrapMode: Text.Wrap
    horizontalAlignment: Text.AlignHCenter
    Layout.fillWidth: true
    Layout.fillHeight: true
  }
}
