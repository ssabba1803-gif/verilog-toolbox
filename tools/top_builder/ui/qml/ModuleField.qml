import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 한 줄 컴팩트 Top 모듈명 입력칸. 오류는 테두리 색 + 툴팁으로 표시한다.
RowLayout {
  id: field
  property alias text: input.text
  property string errorText: ""
  signal edited(string value)
  spacing: 4

  Text {
    text: "Top 모듈명"
    color: Theme.textDim
    font.pixelSize: 11
  }
  TextField {
    id: input
    Layout.fillWidth: true
    Layout.preferredHeight: 28
    color: Theme.textMain
    placeholderText: "top"
    placeholderTextColor: Theme.textDim
    selectByMouse: true
    font.family: Theme.mono
    font.pixelSize: 12
    background: Rectangle {
      radius: 8
      color: "#12FFFFFF"
      border.width: 1
      border.color: field.errorText.length > 0 ? Theme.danger
                                                : "#30FFFFFF"
    }
    onTextEdited: field.edited(text)
  }
  ToolTip.visible: field.errorText.length > 0 && hover.hovered
  ToolTip.delay: 200
  ToolTip.text: "▲ [설정 확인] " + field.errorText
                + " — 영문/밑줄로 시작하는 모듈명을 입력하세요"
  HoverHandler { id: hover }
}
