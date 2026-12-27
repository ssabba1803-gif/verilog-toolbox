import QtQuick
import QtQuick.Layouts

// 저장 전 확인 줄: 포트·바이패스 규칙·오류/경고 건수를 파일 저장 전에 보여 준다.
GlassPanel {
  id: bar
  implicitHeight: 48
  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 12
    anchors.rightMargin: 12
    spacing: 8
    Text {
      text: "저장 전 확인"
      color: Theme.textMain
      font.pixelSize: 12
      font.bold: true
    }
    Flow {
      Layout.fillWidth: true
      spacing: 6
      Repeater {
        model: [
          { label: "총 포트 " + (bypassBuilder.ui.totalPortCount || 0)
              + " (입력 " + (bypassBuilder.ui.inputCount || 0) + " · 출력 "
              + (bypassBuilder.ui.outputCount || 0) + ")",
            color: Theme.accent },
          { label: "직결 " + (bypassBuilder.ui.directCount || 0),
            color: Theme.textBody },
          { label: "PREADY=1 " + (bypassBuilder.ui.preadyCount || 0),
            color: Theme.textBody },
          { label: "상수 " + (bypassBuilder.ui.constCount || 0),
            color: Theme.textBody },
          { label: "기본 0 대체 " + (bypassBuilder.ui.zeroCount || 0),
            color: Theme.textBody },
          { label: "경고 " + (bypassBuilder.ui.warningCount || 0) + "건",
            color: Theme.warn },
          { label: "오류 " + (bypassBuilder.ui.errorCount || 0) + "건",
            color: (bypassBuilder.ui.errorCount || 0) > 0 ? Theme.danger
                                                          : Theme.success }
        ]
        delegate: Rectangle {
          radius: 8
          implicitHeight: 22
          implicitWidth: chipText.implicitWidth + 16
          color: "#14FFFFFF"
          border.width: 1
          border.color: "#22FFFFFF"
          Text {
            id: chipText
            anchors.centerIn: parent
            text: modelData.label
            color: modelData.color
            font.pixelSize: 10
            font.bold: true
          }
        }
      }
    }
  }
}
