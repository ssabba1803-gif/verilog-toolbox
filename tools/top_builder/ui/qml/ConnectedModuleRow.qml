import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 연결된 모듈 한 줄: 인스턴스명 · 모듈명 · de/APB 신호 수.
// 클릭하면 연결도에서 그 모듈 강조를 토글한다.
Rectangle {
  id: row
  property var entry: modelData
  readonly property bool sel: (topBuilder.ui.diagramSelected || "")
      === (row.entry ? row.entry.instance : "")
  width: ListView.view ? ListView.view.width
      - (ListView.view.contentHeight > ListView.view.height ? 10 : 0) : 0
  height: 34
  radius: 9
  color: row.sel ? Theme.accentTint
                 : (area.containsMouse ? "#14FFFFFF" : "#0AFFFFFF")
  border.width: row.sel ? 1 : 0
  border.color: Theme.accentStrong

  Column {
    anchors.left: parent.left
    anchors.leftMargin: 8
    anchors.right: badges.left
    anchors.rightMargin: 6
    anchors.verticalCenter: parent.verticalCenter
    spacing: 1
    Text {
      width: parent.width
      text: row.entry ? row.entry.instance : ""
      color: row.sel ? Theme.accent : Theme.textMain
      font.family: Theme.mono
      font.pixelSize: 12
      font.bold: row.sel
      elide: Text.ElideMiddle
    }
    Text {
      width: parent.width
      text: row.entry ? row.entry.module : ""
      color: Theme.textDim
      font.pixelSize: 10
      elide: Text.ElideMiddle
    }
  }
  Row {
    id: badges
    anchors.right: parent.right
    anchors.rightMargin: 8
    anchors.verticalCenter: parent.verticalCenter
    spacing: 4
    Rectangle {
      visible: (row.entry ? row.entry.de : 0) > 0
      radius: 8
      implicitHeight: 18
      implicitWidth: deText.implicitWidth + 10
      color: "#1A0284C7"
      Text {
        id: deText
        anchors.centerIn: parent
        text: "de " + (row.entry ? row.entry.de : 0)
        color: "#38BDF8"
        font.pixelSize: 10
        font.bold: true
      }
    }
    Rectangle {
      visible: (row.entry ? row.entry.apb : 0) > 0
      radius: 8
      implicitHeight: 18
      implicitWidth: apbText.implicitWidth + 10
      color: "#268B5CF6"
      Text {
        id: apbText
        anchors.centerIn: parent
        text: "APB " + (row.entry ? row.entry.apb : 0)
        color: Theme.accent
        font.pixelSize: 10
        font.bold: true
      }
    }
  }
  MouseArea {
    id: area
    anchors.fill: parent
    hoverEnabled: true
    cursorShape: Qt.PointingHandCursor
    onClicked: topBuilder.toggleDiagramModule(
        row.entry ? row.entry.instance : "")
  }
  ToolTip.visible: area.containsMouse
  ToolTip.delay: 450
  ToolTip.text: row.sel ? "클릭하면 강조 해제"
                         : "클릭하면 연결도에서 강조"
}
