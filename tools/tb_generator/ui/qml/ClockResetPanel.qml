import QtQuick
import QtQuick.Layouts

// ② 클럭·리셋 자동 인식 결과 확인(이름 수정 가능) + 리셋 액티브 레벨.
GlassPanel {
  id: panel
  property var ui: ({})
  signal clockEdited(string value)
  signal resetEdited(string value)
  signal polarityToggled(bool value)
  implicitHeight: body.implicitHeight + 26
  ColumnLayout {
    id: body
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.top: parent.top
    anchors.margins: 13
    spacing: 8
    Text {
      text: "② 클럭·리셋 자동 인식 — 다르면 이름을 직접 고치세요"
      color: Theme.textMain
      font.pixelSize: 13
      font.bold: true
    }
    RowLayout {
      Layout.fillWidth: true
      spacing: 10
      Text { text: "클럭 포트"; color: Theme.textDim; font.pixelSize: 11 }
      MonoField {
        text: panel.ui.clockName || ""
        fallbackText: "자동 감지 (예: clk)"
        onTextEdited: function (t) { panel.clockEdited(t) }
      }
      Text { text: "리셋 포트"; color: Theme.textDim; font.pixelSize: 11 }
      MonoField {
        text: panel.ui.resetName || ""
        fallbackText: "자동 감지 (예: rst_n)"
        onTextEdited: function (t) { panel.resetEdited(t) }
      }
      ToggleSwitch {
        checked: panel.ui.resetActiveLow === true
        onToggled: function (v) { panel.polarityToggled(v) }
      }
      Text {
        text: "리셋은 0일 때 동작"
        color: Theme.textBody
        font.pixelSize: 11
        Layout.fillWidth: true
      }
    }
    Text {
      text: "감지 결과 — 클럭: " + ((panel.ui.clockName || "").length > 0
              ? panel.ui.clockName : "없음 (내부 tb_clk 사용)")
            + " · 리셋: " + ((panel.ui.resetName || "").length > 0
              ? panel.ui.resetName + (panel.ui.resetActiveLow === true
                  ? " (0에서 동작)" : " (1에서 동작)")
              : "없음 (대기만 함)")
      color: Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideRight
      Layout.fillWidth: true
    }
  }
}
