import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 모듈 한 줄의 인스턴스 이름 입력칸. 쉼표로 여러 이름을 적는다.
RowLayout {
  id: field
  property string text: ""
  signal nameEdited(string value)

  spacing: 6
  Text {
    text: "인스턴스 이름"
    color: Theme.textDim
    font.pixelSize: 11
    Layout.preferredWidth: 68
  }
  TextField {
    id: input
    Layout.fillWidth: true
    Layout.preferredHeight: 28
    text: field.text
    color: Theme.textMain
    selectByMouse: true
    font.family: Theme.mono
    font.pixelSize: 11
    placeholderText: "자동 이름"
    placeholderTextColor: Theme.textDim
    background: Rectangle {
      radius: 7
      color: "#12FFFFFF"
      border.width: 1
      border.color: input.activeFocus ? Theme.accent : "#30FFFFFF"
    }
    onEditingFinished: {
      if (text !== field.text) { field.nameEdited(text) }
    }
  }
  Connections {
    target: field
    function onTextChanged() {
      if (!input.activeFocus) { input.text = field.text }
    }
  }
}
