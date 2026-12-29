import QtQuick
import QtQuick.Layouts

// 복사/저장 버튼: 이미지 복사(PNG) · PPTX 저장. PPT 도형 복사는 캔버스 위
// 복사 아이콘 버튼이 맡는다.
RowLayout {
  id: bar
  property var ui: ({})
  signal pptxRequested()

  spacing: 8
  PillButton {
    text: "이미지 복사"
    iconSource: "icons/image.svg"
    tip: "연결도를 PNG 이미지로 복사"
    enabled: bar.ui.hasTrace === true && bar.ui.canPng === true
    onClicked: signalTracer.copyPng()
  }
  PillButton {
    text: "PPTX 저장"
    iconSource: "icons/slides.svg"
    tip: "4:3 PPTX 파일로 저장"
    enabled: bar.ui.hasTrace === true
    onClicked: bar.pptxRequested()
  }
  Text {
    Layout.fillWidth: true
    text: (bar.ui.savedNote || "").length > 0
          ? bar.ui.savedNote
          : "복사 아이콘으로 도형을 복사한 뒤 PowerPoint에서 [도형으로 변환]하세요."
    color: (bar.ui.savedNote || "").length > 0
           ? Theme.success : Theme.textDim
    font.pixelSize: 11
    elide: Text.ElideRight
  }
}
