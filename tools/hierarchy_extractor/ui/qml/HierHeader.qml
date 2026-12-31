import QtQuick
import QtQuick.Layouts

// 상단 한 줄: Hier Tree · 폴더 → 계층 Excel · 폴더 열기 · 입력 경로.
RowLayout {
  id: bar
  property string pathText: ""
  signal folderRequested()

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
  Rectangle {
    width: 1
    height: 18
    color: Theme.borderMid
    Layout.leftMargin: 2
    Layout.rightMargin: 2
  }
  Item {
    Layout.fillWidth: true
    Layout.minimumWidth: 40
    Layout.preferredHeight: 24
    Text {
      anchors.fill: parent
      horizontalAlignment: Text.AlignRight
      verticalAlignment: Text.AlignVCenter
      text: bar.pathText
      color: Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideMiddle
    }
  }
}
