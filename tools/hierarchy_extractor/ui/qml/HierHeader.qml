import QtQuick
import QtQuick.Layouts

// 상단 한 줄: Hier Tree · 폴더 → 계층 Excel · 폴더 열기 · Signal Tracer 진입 ·
// 폴더 경로(버튼 바로 옆, 가운데 생략).
RowLayout {
  id: bar
  property string pathText: ""
  property bool showEntry: true  // --popup 단일 창에서는 숨긴다
  signal folderRequested()
  signal signalTracerRequested()

  z: 50
  spacing: 6

  Text {
    text: "Hier Tree"
    color: Theme.textMain
    font.pixelSize: 18
    font.bold: true
  }
  Text {
    text: "폴더 → 계층 Excel · 문법 검사"
    color: Theme.textDim
    font.pixelSize: 11
    Layout.alignment: Qt.AlignBottom
    Layout.bottomMargin: 2
    Layout.rightMargin: 4
  }
  HeaderIconButton {
    objectName: "hierFolderButton"
    iconSource: "icons/folder_open.svg"
    tip: "RTL 폴더 열기 (전체 계층 추출)"
    onClicked: bar.folderRequested()
  }
  // 이 Hier Tree 화면(폴더·결과·선택 탭)은 그대로 둔 채 Signal Tracer로 넘어간다.
  Rectangle {
    objectName: "hierSignalTracerButton"
    visible: bar.showEntry
    implicitWidth: stRow.implicitWidth + 24
    implicitHeight: 30
    Layout.preferredHeight: 30
    Layout.alignment: Qt.AlignVCenter
    radius: Theme.radiusChip
    color: stArea.containsMouse ? Theme.accentTint : "#1B1E2C"
    border.width: 1
    border.color: stArea.containsMouse ? Theme.accent : Theme.accentStrong
    Row {
      id: stRow
      anchors.centerIn: parent
      spacing: 5
      Text {
        anchors.verticalCenter: parent.verticalCenter
        text: "Signal Tracer 열기"
        color: Theme.accent
        font.pixelSize: 13
        font.bold: true
      }
      Text {
        anchors.verticalCenter: parent.verticalCenter
        text: "→"
        color: Theme.accent
        font.pixelSize: 13
        font.bold: true
      }
    }
    MouseArea {
      id: stArea
      anchors.fill: parent
      hoverEnabled: true
      cursorShape: Qt.PointingHandCursor
      onClicked: bar.signalTracerRequested()
    }
  }
  Rectangle {
    width: 1
    height: 18
    color: Theme.borderMid
    Layout.leftMargin: 2
    Layout.rightMargin: 2
  }
  Item {
    objectName: "hierPathText"
    Layout.fillWidth: true
    Layout.minimumWidth: 40
    Layout.leftMargin: 4
    Layout.preferredHeight: 24
    Text {
      anchors.fill: parent
      horizontalAlignment: Text.AlignLeft
      verticalAlignment: Text.AlignVCenter
      text: bar.pathText
      color: Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideMiddle
    }
  }
}
