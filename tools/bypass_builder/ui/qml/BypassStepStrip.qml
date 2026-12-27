import QtQuick
import QtQuick.Layouts

// 한 화면에 순서대로 보이는 3단계:
// Excel 열기 → Verilog 미리보기 → _bypass.v 저장.
RowLayout {
  id: strip
  property bool hasFile: false
  property bool codeReady: false

  spacing: 8

  Repeater {
    model: [
      "① Excel(.xlsx) 열기 (또는 템플릿 다운로드)",
      "② Verilog 미리보기",
      "③ <모듈명>_bypass.v 저장"
    ]
    delegate: Rectangle {
      Layout.fillWidth: true
      implicitHeight: 32
      radius: 8
      property bool active: index === 0
          || (strip.hasFile && strip.codeReady && index >= 1)
      color: active ? "#26E03E63" : "#0AFFFFFF"
      border.width: 1
      border.color: active ? "#80E03E63" : "#18FFFFFF"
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
