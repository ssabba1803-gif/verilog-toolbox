import QtQuick
import QtQuick.Layouts

// 저장 전 확인: 포트·생성 파일·경고·오류 건수를 파일 저장 없이 요약한다.
GlassPanel {
  id: strip
  property var ui: ({})
  visible: strip.ui.hasFile === true
  implicitHeight: body.implicitHeight + 18
  ColumnLayout {
    id: body
    anchors.fill: parent
    anchors.margins: 9
    spacing: 5
    RowLayout {
      Layout.fillWidth: true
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
            { label: "총 포트 " + (strip.ui.portCount || 0) + " (입력 "
                + (strip.ui.inputCount || 0) + " · 출력 "
                + (strip.ui.outputCount || 0) + ")", color: Theme.accent },
            { label: strip.ui.hasInit === true
                ? "생성 파일 4종 (.v .tcl .coe .hex)"
                : "생성 파일 2종 (.v .tcl)" ,
              color: Theme.textBody },
            { label: "경고 " + (strip.ui.warningCount || 0) + "건",
              color: Theme.warn },
            { label: "오류 " + (strip.ui.errorCount || 0) + "건",
              color: (strip.ui.errorCount || 0) > 0 ? Theme.danger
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
}
