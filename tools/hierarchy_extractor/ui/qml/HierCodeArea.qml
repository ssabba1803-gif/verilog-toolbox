import QtQuick
import QtQuick.Controls

// ③ 미리보기 텍스트 영역(읽기 전용, 복사 선택 가능) + 세로·가로 스크롤바.
// 내용이 넘칠 때만 보라색 스크롤바가 보이고 휠·드래그로 스크롤한다.
ScrollView {
  id: area
  property string textValue: ""
  clip: true

  ScrollBar.vertical: ScrollBar {
    id: vbar
    parent: area
    x: area.mirrored ? 0 : area.width - width
    y: area.topPadding
    height: area.availableHeight
    width: 10
    policy: ScrollBar.AsNeeded
    visible: vbar.size < 1.0
    contentItem: Rectangle {
      implicitWidth: 6
      implicitHeight: 6
      radius: 3
      color: vbar.pressed ? Theme.accentStrong : Theme.accent
      opacity: vbar.pressed ? 1.0 : 0.75
    }
    background: Rectangle { implicitWidth: 10; color: "#14FFFFFF" }
  }
  ScrollBar.horizontal: ScrollBar {
    id: hbar
    parent: area
    x: area.leftPadding
    y: area.height - height
    width: area.availableWidth
    height: 10
    policy: ScrollBar.AsNeeded
    visible: hbar.size < 1.0
    contentItem: Rectangle {
      implicitWidth: 6
      implicitHeight: 6
      radius: 3
      color: hbar.pressed ? Theme.accentStrong : Theme.accent
      opacity: hbar.pressed ? 1.0 : 0.75
    }
    background: Rectangle { implicitHeight: 10; color: "#14FFFFFF" }
  }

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
