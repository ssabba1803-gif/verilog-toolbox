import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 연결 점검 한 줄의 Top Net Name / Top Type 편집 칸. Enter·포커스 아웃·[적용]
// 시에만 한 번에 두 값을 반영해 입력 중 목록이 다시 그려지는 문제를 막는다.
RowLayout {
  id: fields
  property var entry: ({})
  Layout.fillWidth: true
  spacing: 6

  function applyFields() {
    var n = netField.text
    var t = typeField.text
    if (n !== (fields.entry.topNet || "")
        || t !== (fields.entry.topType || "")) {
      topBuilder.setRowFields(fields.entry.file, fields.entry.row, n, t)
    }
  }
  Text {
    text: "Top Net Name"
    color: Theme.textDim
    font.pixelSize: 10
  }
  TextField {
    id: netField
    Layout.fillWidth: true
    Layout.preferredWidth: 150
    implicitHeight: 28
    text: fields.entry.topNet || ""
    placeholderText: "예: data_in / NC / 1'b0"
    color: Theme.textMain
    selectionColor: Theme.accent
    selectedTextColor: Theme.accentDark
    font.family: Theme.mono
    font.pixelSize: 11
    onEditingFinished: fields.applyFields()
    background: Rectangle {
      color: "#0FFFFFFF"
      radius: 6
      border.width: 1
      border.color: netField.activeFocus ? Theme.accent
                                         : "#28FFFFFF"
    }
  }
  Text {
    text: "Top Type"
    color: Theme.textDim
    font.pixelSize: 10
  }
  TextField {
    id: typeField
    Layout.preferredWidth: 104
    implicitHeight: 28
    text: fields.entry.topType || ""
    placeholderText: "input/output/wire"
    color: Theme.textMain
    selectionColor: Theme.accent
    selectedTextColor: Theme.accentDark
    font.family: Theme.mono
    font.pixelSize: 11
    onEditingFinished: fields.applyFields()
    background: Rectangle {
      color: "#0FFFFFFF"
      radius: 6
      border.width: 1
      border.color: typeField.activeFocus ? Theme.accent
                                          : "#28FFFFFF"
    }
  }
  PillButton {
    text: "적용"
    implicitHeight: 26
    onClicked: fields.applyFields()
  }
}
