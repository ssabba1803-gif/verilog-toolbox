import QtQuick
import QtQuick.Layouts

// 저장 전 확인 칩 한 줄(외곽·제목 없는 프레임리스 요약).
Item {
  id: strip
  property var ui: ({})
  visible: strip.ui.hasFile === true
  implicitHeight: 24

  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 2
    anchors.rightMargin: 2
    spacing: 6
    Text {
      text: "점검"
      color: Theme.textDim
      font.pixelSize: 11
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
    Text {
      visible: (strip.ui.errorCount || 0) === 0
            && (strip.ui.warningCount || 0) === 0
      text: "점검 항목 없음"
      color: Theme.textDim
      font.pixelSize: 11
    }
  }
}
