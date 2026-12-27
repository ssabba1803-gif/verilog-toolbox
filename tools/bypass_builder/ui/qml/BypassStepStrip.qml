import QtQuick
import QtQuick.Layouts

// 한 화면에 순서대로 보이는 4단계:
// 파일 열기 → 규칙 미리보기 → Verilog 미리보기 → _bypass.v 저장.
RowLayout {
  id: strip
  property bool hasFile: false
  property bool codeReady: false

  spacing: 8

  Repeater {
    model: [
      "① Excel/.v 열기 (또는 템플릿 다운로드)",
      "② 규칙 미리보기",
      "③ Verilog 미리보기",
      "④ <모듈명>_bypass.v 저장"
    ]
    delegate: Rectangle {
      Layout.fillWidth: true
      implicitHeight: 32
      radius: 8
      property bool active: index === 0
          || (strip.hasFile && index === 1)
          || (strip.hasFile && strip.codeReady && index >= 2)
      color: active ? "#26BFFF4A" : "#0AFFFFFF"
      border.width: 1
      border.color: active ? "#80BFFF4A" : "#18FFFFFF"
      Text {
        anchors.centerIn: parent
        text: modelData
        color: parent.active ? Theme.accent : Theme.textDim
        font.pixelSize: 11
        font.bold: parent.active
      }
    }
  }
}
