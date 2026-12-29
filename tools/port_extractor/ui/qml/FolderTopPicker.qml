import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 폴더 일괄 추출에서 Top 후보를 고르는 콤보형 버튼. ""는 미사용.
Item {
  id: picker
  property var options: []
  property string current: ""
  signal picked(string name)
  readonly property bool popupOpen: popup.opened
  readonly property int curIndex: {
    for (var i = 0; i < options.length; ++i) {
      if (options[i].name === current) { return i }
    }
    return 0
  }
  implicitWidth: 230
  implicitHeight: 30

  Rectangle {
    anchors.fill: parent
    radius: Theme.radiusInput
    color: "#0AFFFFFF"
    border.width: 1
    border.color: popup.opened ? Theme.accent : "#30FFFFFF"
    Text {
      anchors.left: parent.left; anchors.leftMargin: 10
      anchors.right: arrow.left; anchors.rightMargin: 6
      anchors.verticalCenter: parent.verticalCenter
      text: picker.options.length > 0 && picker.curIndex >= 0
            && picker.options[picker.curIndex] !== undefined
            ? "Top: " + picker.options[picker.curIndex].label
            : "Top: 미사용"
      color: Theme.textMain; font.pixelSize: 12; elide: Text.ElideRight
    }
    Text {
      id: arrow
      anchors.right: parent.right; anchors.rightMargin: 10
      anchors.verticalCenter: parent.verticalCenter
      text: "▾"; color: Theme.accent; font.pixelSize: 12
    }
    MouseArea {
      anchors.fill: parent
      cursorShape: Qt.PointingHandCursor
      onClicked: popup.open()
    }
  }

  Popup {
    id: popup
    x: 0; y: picker.height + 4
    width: Math.max(picker.width, 240)
    implicitHeight: Math.min(216, picker.options.length * 32 + 16)
    padding: 6; modal: false; focus: true
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
    background: Rectangle {
      color: "#F21A1C26"; radius: 10; border.width: 1
      border.color: Theme.accent
    }
    ListView {
      id: list
      anchors.fill: parent
      clip: true; spacing: 2
      model: picker.options
      ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }
      delegate: Rectangle {
        width: list.width; height: 30; radius: 6
        color: index === picker.curIndex ? "#228B5CF6" : "transparent"
        Text {
          anchors.left: parent.left; anchors.leftMargin: 10
          anchors.verticalCenter: parent.verticalCenter
          text: modelData.label
          color: Theme.textMain; font.pixelSize: 12
        }
        MouseArea {
          anchors.fill: parent
          cursorShape: Qt.PointingHandCursor
          onClicked: {
            picker.picked(modelData.name)
            popup.close()
          }
        }
      }
    }
  }
}
