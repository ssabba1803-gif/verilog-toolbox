import QtQuick
import QtQuick.Layouts

// 복사/저장 버튼 3종: PPT 도형 복사(SVG) · 이미지 복사(PNG) · PPTX 저장.
RowLayout {
  id: bar
  property var ui: ({})
  signal pptxRequested()

  spacing: 8
  PillButton {
    text: "PPT 도형 복사"
    primary: true
    highlight: true
    enabled: bar.ui.hasTrace === true
    onClicked: signalTracer.copySvg()
  }
  PillButton {
    text: "이미지 복사"
    enabled: bar.ui.hasTrace === true && bar.ui.canPng === true
    onClicked: signalTracer.copyPng()
  }
  PillButton {
    text: "PPTX 저장"
    enabled: bar.ui.hasTrace === true
    onClicked: bar.pptxRequested()
  }
  Text {
    Layout.fillWidth: true
    text: (bar.ui.savedNote || "").length > 0
          ? bar.ui.savedNote
          : "PPT 붙여넣기 후 [도형으로 변환]을 누르면 개별 도형으로 편집됩니다."
    color: (bar.ui.savedNote || "").length > 0
           ? Theme.success : Theme.textDim
    font.pixelSize: 11
    elide: Text.ElideRight
  }
}
