import QtQuick
import QtQuick.Controls

// 최근 연 파일 드롭다운(헤더 아이콘 버튼). 파일명은 진하게, 경로는 희미하게.
// 없는 파일은 "(이동/삭제됨)"으로 보이고 클릭하면 정리 안내가 뜬다.
Item {
  id: root
  objectName: "recentMenuRoot"
  property var entries: []
  property string tip: "최근 파일"
  signal chosen(string path)
  z: 100
  implicitWidth: 30
  implicitHeight: 30

  HeaderIconButton {
    id: btn
    anchors.fill: parent
    iconSource: "icons/rotate.svg"
    tip: root.entries.length > 0
         ? root.tip + " (" + root.entries.length + "개)"
         : root.tip
    enabled: root.entries.length > 0
    onClicked: pop.visible = !pop.visible
  }
  Rectangle {
    id: pop
    objectName: "recentPopup"
    visible: false
    z: 200
    x: root.width - width
    y: root.height + 6
    width: 340
    height: Math.min(root.entries.length * 46 + 12, 300)
    radius: Theme.radiusButton
    color: "#FF1E202C"
    border.width: 1
    border.color: "#40FFFFFF"

    ListView {
      anchors.fill: parent
      anchors.margins: 6
      clip: true
      model: root.entries
      delegate: Rectangle {
        id: row
        width: ListView.view.width
        height: 40
        radius: 8
        color: hover.containsMouse ? "#18FFFFFF" : "transparent"
        Text {
          x: 10
          y: 4
          width: parent.width - 20
          text: (modelData.exists ? "" : "(이동/삭제됨) ") + modelData.name
          color: modelData.exists ? Theme.textMain : Theme.warn
          font.pixelSize: 13
          font.bold: true
          elide: Text.ElideMiddle
        }
        Text {
          x: 10
          y: 22
          width: parent.width - 20
          text: modelData.dir
          color: Theme.textDim
          font.pixelSize: 10
          elide: Text.ElideMiddle
        }
        MouseArea {
          id: hover
          anchors.fill: parent
          hoverEnabled: true
          cursorShape: Qt.PointingHandCursor
          onClicked: {
            pop.visible = false
            root.chosen(modelData.path)
          }
        }
      }
    }
  }
}
