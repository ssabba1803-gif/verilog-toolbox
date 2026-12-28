import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Top 파일 안 같은 모듈의 인스턴스가 여러 개일 때 고르는 콤보형 버튼.
Item {
  id: picker
  property var items: []
  property int currentIndex: 0
  signal picked(int index)
  readonly property bool popupOpen: popup.opened
  implicitWidth: 190
  implicitHeight: 30

  Rectangle {
    anchors.fill: parent
    radius: 8
    color: "#0AFFFFFF"
    border.width: 1
    border.color: popup.opened ? Theme.accent : "#30FFFFFF"
    Text {
      anchors.left: parent.left; anchors.leftMargin: 10
      anchors.right: arrow.left; anchors.rightMargin: 6
      anchors.verticalCenter: parent.verticalCenter
      text: picker.items.length > 0 && picker.currentIndex >= 0
            ? picker.items[picker.currentIndex] : "인스턴스 선택"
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
    width: Math.max(picker.width, 190)
    implicitHeight: Math.min(216, picker.items.length * 32 + 16)
    padding: 6; modal: false; focus: true
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
    background: Rectangle {
      color: "#F2141014"; radius: 10; border.width: 1
      border.color: Theme.accent
    }
    ListView {
      id: list
      anchors.fill: parent
      clip: true; spacing: 2
      model: picker.items
      ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }
      delegate: Rectangle {
        width: list.width; height: 30; radius: 6
        color: index === picker.currentIndex ? "#22E03E63" : "transparent"
        Text {
          anchors.left: parent.left; anchors.leftMargin: 10
          anchors.verticalCenter: parent.verticalCenter
          text: modelData; color: Theme.textMain; font.pixelSize: 12
        }
        MouseArea {
          anchors.fill: parent
          cursorShape: Qt.PointingHandCursor
          onClicked: { picker.picked(index); popup.close() }
        }
      }
    }
  }
}
