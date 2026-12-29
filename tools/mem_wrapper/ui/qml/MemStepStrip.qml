import QtQuick
import QtQuick.Layouts

// 한 화면에 순서대로 보이는 4단계:
// Excel 열기 → 메모리 요약 카드 → 미리보기 탭 → 래퍼 + TCL + 초기값 저장.
RowLayout {
  id: strip
  property bool hasFile: false
  property bool codeReady: false

  spacing: 8

  Repeater {
    model: [
      "① Excel(.xlsx) 열기 (또는 템플릿 다운로드)",
      "② 메모리 요약 카드",
      "③ 미리보기 탭 (.v / .tcl / .coe / .hex)",
      "④ 래퍼 + TCL + 초기값 저장"
    ]
    delegate: Rectangle {
      Layout.fillWidth: true
      implicitHeight: 32
      radius: 8
      property bool active: index === 0
          || (strip.hasFile && strip.codeReady && index >= 1)
      color: active ? "#268B5CF6" : "#0AFFFFFF"
      border.width: 1
      border.color: active ? "#808B5CF6" : "#18FFFFFF"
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
