import QtQuick
import QtQuick.Controls

// ③ 미리보기 코드 영역(읽기 전용, 복사 선택 가능).
ScrollView {
  id: area
  property string textValue: ""
  property bool showWhenReady: false
  visible: showWhenReady
  clip: true

  function copyAll() {
    editArea.selectAll()
    editArea.copy()
    editArea.deselect()
  }

  TextArea {
    id: editArea
    readOnly: true
    selectByMouse: true
    text: area.textValue
    color: Theme.textBody
    selectionColor: Theme.accent
    selectedTextColor: Theme.accentDark
    font.family: Theme.mono
    font.pixelSize: 12
    wrapMode: TextEdit.NoWrap
    background: Rectangle {
      color: "#0AFFFFFF"
      radius: 10
    }
  }
}
