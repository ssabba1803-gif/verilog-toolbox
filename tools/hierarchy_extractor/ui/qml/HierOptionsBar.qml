import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// ③ 옵션: Top 선택(후보 2개 이상) · 제외 패턴 · -D 매크로 · 다시 추출.
GlassPanel {
  id: bar
  property var ui: ({})
  signal topChosen(string top)
  signal applyRequested(string excludes, string defines)

  implicitHeight: 52

  RowLayout {
    anchors.fill: parent
    anchors.margins: 8
    spacing: 8
    Text {
      text: "Top"
      color: Theme.textDim
      font.pixelSize: 11
    }
    ComboBox {
      id: topBox
      implicitWidth: 140
      model: bar.ui.topCandidates || []
      currentIndex: Math.max(0, model.indexOf(bar.ui.selectedTop || ""))
      onActivated: function (index) {
        if (index >= 0) { bar.topChosen(model[index]) }
      }
    }
    Text {
      text: "제외 패턴"
      color: Theme.textDim
      font.pixelSize: 11
    }
    TextField {
      id: exField
      Layout.fillWidth: true
      placeholderText: "예: tb/, sim/, *_bak.v"
      text: bar.ui.excludeText || ""
      color: Theme.textMain
      font.pixelSize: 12
      onAccepted: bar.applyRequested(exField.text, defField.text)
    }
    Text {
      text: "-D 매크로"
      color: Theme.textDim
      font.pixelSize: 11
    }
    TextField {
      id: defField
      Layout.preferredWidth: 170
      placeholderText: "예: FPGA_MEM, WIDTH=8"
      text: bar.ui.definesText || ""
      color: Theme.textMain
      font.pixelSize: 12
      onAccepted: bar.applyRequested(exField.text, defField.text)
    }
    PillButton {
      text: "다시 추출"
      onClicked: bar.applyRequested(exField.text, defField.text)
    }
  }
}
