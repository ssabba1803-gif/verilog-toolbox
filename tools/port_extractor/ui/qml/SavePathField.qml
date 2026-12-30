import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts

// 상단 저장 경로 표시: 클릭하면 Excel 저장 폴더를 고른다.
Item {
  id: field
  property string path: ""
  signal dirChosen(string path)

  implicitHeight: 24

  FolderDialog {
    id: dirDialog
    title: "Excel 저장 폴더 선택"
    onAccepted: field.dirChosen(selectedFolder)
  }
  RowLayout {
    anchors.fill: parent
    spacing: 4
    layoutDirection: Qt.RightToLeft
    Image {
      visible: field.path.length > 0
      Layout.preferredWidth: 13
      Layout.preferredHeight: 13
      source: "icons/folder.svg"
      sourceSize.width: 26
      sourceSize.height: 26
      smooth: true
      opacity: pathArea.containsMouse ? 1.0 : 0.7
    }
    Text {
      Layout.fillWidth: true
      horizontalAlignment: Text.AlignRight
      verticalAlignment: Text.AlignVCenter
      text: field.path
      color: pathArea.containsMouse ? Theme.accent : Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideMiddle
    }
  }
  MouseArea {
    id: pathArea
    anchors.fill: parent
    hoverEnabled: true
    enabled: field.path.length > 0
    cursorShape: Qt.PointingHandCursor
    onClicked: dirDialog.open()
  }
  ToolTip.visible: pathArea.containsMouse && field.path.length > 0
  ToolTip.delay: 350
  ToolTip.text: "클릭하여 저장 폴더 변경\n" + field.path
}
