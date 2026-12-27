import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ColumnLayout {
  id: field
  property alias text: input.text
  property string errorText: ""
  signal edited(string value)
  spacing: 2

  Text {
    text: "모듈명"
    color: Theme.textDim
    font.pixelSize: 11
  }
  TextField {
    id: input
    Layout.fillWidth: true
    Layout.preferredHeight: 34
    color: Theme.textMain
    placeholderText: "apb_reg_map"
    placeholderTextColor: Theme.textDim
    selectByMouse: true
    font.family: Theme.mono
    font.pixelSize: 13
    background: Rectangle {
      radius: 9
      color: "#12FFFFFF"
      border.width: 1
      border.color: field.errorText.length > 0 ? Theme.danger
                                                : "#30FFFFFF"
    }
    onTextEdited: field.edited(text)
  }
  Text {
    visible: field.errorText.length > 0
    text: "▲ [설정 확인] " + field.errorText
            + "  해결: 영문/밑줄로 시작하는 모듈명을 입력하세요"
    color: Theme.danger
    font.pixelSize: 10
    wrapMode: Text.WordWrap
    Layout.fillWidth: true
  }
}
