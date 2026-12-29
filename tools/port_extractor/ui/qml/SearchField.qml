import QtQuick
import QtQuick.Controls

Rectangle {
  id: field
  property alias text: input.text
  property string placeholder: "포트 검색"
  signal edited(string value)

  height: 38
  radius: Theme.radiusInput
  color: "#12141C"
  border.width: 1
  border.color: clearBtn.visible ? Theme.accentStrong : "#2A2D3D"

  Image {
    id: searchIcon
    anchors.left: parent.left
    anchors.leftMargin: 12
    anchors.verticalCenter: parent.verticalCenter
    width: 15
    height: 15
    source: "icons/search.svg"
    sourceSize.width: 30
    sourceSize.height: 30
  }
  TextInput {
    id: input
    anchors.fill: parent
    anchors.leftMargin: 36
    anchors.rightMargin: 34
    verticalAlignment: TextInput.AlignVCenter
    color: Theme.textMain
    selectionColor: Theme.accentStrong
    selectedTextColor: Theme.accentDark
    font.pixelSize: 14
    clip: true
    onTextChanged: field.edited(text)
  }
  Text {
    anchors.left: parent.left
    anchors.leftMargin: 36
    anchors.verticalCenter: parent.verticalCenter
    visible: input.text.length === 0
    text: field.placeholder
    color: Theme.textDim
    font.pixelSize: 14
  }
  Rectangle {
    id: clearBtn
    visible: input.text.length > 0
    anchors.right: parent.right
    anchors.rightMargin: 6
    anchors.verticalCenter: parent.verticalCenter
    width: 24
    height: 24
    radius: 8
    color: clearArea.containsMouse ? "#22FFFFFF" : "transparent"
    ToolTip.visible: clearArea.containsMouse
    ToolTip.delay: 350
    ToolTip.text: "검색어 지우기"
    Image {
      anchors.centerIn: parent
      width: 13
      height: 13
      source: "icons/close.svg"
      sourceSize.width: 26
      sourceSize.height: 26
    }
    MouseArea {
      id: clearArea
      anchors.fill: parent
      hoverEnabled: true
      cursorShape: Qt.PointingHandCursor
      onClicked: {
        input.text = ""
        input.forceActiveFocus()
      }
    }
  }
}
