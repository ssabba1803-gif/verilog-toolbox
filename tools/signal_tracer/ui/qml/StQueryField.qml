import QtQuick
import QtQuick.Controls

// 신호명 검색 입력칸(돋보기 아이콘 + 검색어 지우기 버튼).
Rectangle {
  id: field
  property alias text: input.text
  property string placeholder: "신호명 검색 (예: irq_pending[3:0])"
  signal edited(string value)
  signal accepted(string value)

  implicitHeight: 36
  radius: Theme.radiusInput
  color: "#12141C"
  border.width: 1
  border.color: input.activeFocus ? Theme.accentStrong : "#2A2D3D"

  Image {
    id: searchIcon
    z: 2
    anchors.left: parent.left
    anchors.leftMargin: 11
    anchors.verticalCenter: parent.verticalCenter
    width: 15
    height: 15
    source: "icons/search.svg"
    sourceSize.width: 30
    sourceSize.height: 30
  }
  TextField {
    id: input
    anchors.fill: parent
    leftPadding: 34
    rightPadding: input.text.length > 0 ? 34 : 10
    verticalAlignment: TextInput.AlignVCenter
    placeholderText: field.placeholder
    placeholderTextColor: Theme.textDim
    color: Theme.textMain
    font.pixelSize: 13
    background: Item {}
    onTextEdited: field.edited(input.text)
    onAccepted: field.accepted(input.text)
  }
  PillButton {
    visible: input.text.length > 0
    anchors.right: parent.right
    anchors.rightMargin: 3
    anchors.verticalCenter: parent.verticalCenter
    text: ""
    iconSource: "icons/close.svg"
    tip: "검색어 지우기"
    onClicked: {
      input.text = ""
      field.edited("")
    }
  }
}
