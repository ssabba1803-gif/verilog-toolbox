import QtQuick
import QtQuick.Controls

// 포트 한 행: 클릭=블록도 강조, 체크=복사 선택, 점검 칩=소스 보기.
Item {
  id: row
  required property int index
  required property string direction
  required property string bitDepth
  required property string name
  required property string comment
  required property string status
  required property bool widthKnown
  required property string topNet
  required property string topType
  required property string connectedTo
  required property string checkNote
  required property string checkLabel
  required property bool issue
  required property var concatItems
  property bool selected: false
  property bool active: false
  property bool expanded: false
  readonly property bool canExpand: topType === "concat"
  signal toggled()
  signal activated()
  signal expandToggled()
  signal checkClicked()

  height: 31 + (expanded ? detail.implicitHeight + 2 : 0)
  function tipText() {
    if (row.checkNote.length > 0) { return row.checkNote }
    if (row.status.length > 0) { return row.status }
    return row.comment
  }

  Rectangle {
    id: body
    width: row.width
    height: 31
    radius: 8
    color: row.active ? Theme.accentTint
        : (row.selected ? "#26A78BFA"
        : (row.issue ? "#1AFBBF24"
        : (rowArea.containsMouse ? "#14FFFFFF" : "transparent")))
    border.width: row.active ? 1 : 0
    border.color: row.active ? Theme.accentStrong : "transparent"

    MouseArea {
      id: rowArea
      anchors.fill: parent
      hoverEnabled: true
      cursorShape: Qt.PointingHandCursor
      onClicked: row.activated()
    }
    ToolTip.visible: rowArea.containsMouse && row.tipText().length > 0
    ToolTip.delay: 420
    ToolTip.text: row.tipText()
    PortRowCells { anchors.fill: parent; host: row }
  }
  ConcatDetail {
    id: detail
    visible: row.expanded
    x: 0; y: 33
    width: row.width
    items: row.concatItems
  }
}
