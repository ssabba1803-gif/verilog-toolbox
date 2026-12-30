import QtQuick
import QtQuick.Controls

// 다크 테마 드롭다운: options = [{name, label}], value = 선택된 name.
Rectangle {
  id: dd
  property var options: []
  property string value: ""
  property string tip: ""
  property bool open: false
  readonly property string currentLabel: findLabel(value)
  signal chosen(string name)

  function findLabel(name) {
    for (var i = 0; i < options.length; ++i) {
      if (options[i].name === name) { return options[i].label }
    }
    return name
  }

  implicitHeight: 30
  implicitWidth: 150
  radius: Theme.radiusInput
  color: area.containsMouse ? "#20FFFFFF" : "#14FFFFFF"
  border.width: 1
  border.color: dd.open ? Theme.accentStrong : "#2A2D3D"

  ToolTip.visible: dd.tip.length > 0 && area.containsMouse
  ToolTip.delay: 400
  ToolTip.text: dd.tip

  Text {
    anchors.left: parent.left
    anchors.leftMargin: 10
    anchors.right: arrow.left
    anchors.rightMargin: 6
    anchors.verticalCenter: parent.verticalCenter
    text: dd.currentLabel
    color: Theme.textMain
    font.family: Theme.mono
    font.pixelSize: 12
    elide: Text.ElideRight
  }
  Text {
    id: arrow
    anchors.right: parent.right
    anchors.rightMargin: 10
    anchors.verticalCenter: parent.verticalCenter
    text: "▾"
    color: Theme.textDim
    font.pixelSize: 11
  }
  MouseArea {
    id: area
    anchors.fill: parent
    hoverEnabled: true
    cursorShape: Qt.PointingHandCursor
    onClicked: dd.open = !dd.open
  }
  Popup {
    y: dd.height + 2
    width: dd.width
    visible: dd.open
    modal: false
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
    padding: 4
    background: Rectangle {
      color: Theme.panelStrong
      radius: 10
      border.width: 1
      border.color: Theme.borderMid
    }
    contentItem: ListView {
      implicitHeight: Math.min(contentHeight, 220)
      model: dd.options
      clip: true
      delegate: Rectangle {
        width: ListView.view.width
        height: 26
        radius: 6
        color: optArea.containsMouse ? "#22FFFFFF" : "transparent"
        Text {
          anchors.verticalCenter: parent.verticalCenter
          anchors.left: parent.left
          anchors.leftMargin: 8
          text: modelData.label
          color: modelData.name === dd.value ? Theme.accent
                                             : Theme.textMain
          font.family: Theme.mono
          font.pixelSize: 12
        }
        MouseArea {
          id: optArea
          anchors.fill: parent
          hoverEnabled: true
          cursorShape: Qt.PointingHandCursor
          onClicked: {
            dd.chosen(modelData.name)
            dd.open = false
          }
        }
      }
    }
  }
}
