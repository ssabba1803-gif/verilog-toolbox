import QtQuick
import QtQuick.Layouts

// 한 화면에 순서대로 보이는 4단계: 파일 열기 → 클럭·리셋 확인 → 미리보기 → 저장.
RowLayout {
  id: strip
  property bool hasFile: false
  property bool codeReady: false

  spacing: 8

  Repeater {
    model: [
      "① .v 또는 .xlsx 열기",
      "② 클럭·리셋 자동 인식 확인",
      "③ 미리보기",
      "④ tb_*.v 저장"
    ]
    delegate: Rectangle {
      Layout.fillWidth: true
      implicitHeight: 32
      radius: 8
      property bool active: index === 0
          || (strip.hasFile && index === 1)
          || (strip.hasFile && strip.codeReady && index >= 2)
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
