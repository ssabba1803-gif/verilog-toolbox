import QtQuick
import QtQuick.Controls

// 맨 아래 프레임리스 점검 목록(0건이면 회색 '점검 항목 없음') + 상태 한 줄.
Item {
  id: checks
  property var issues: []
  property string statusText: ""
  readonly property int shown: Math.min(issues.length, 3)
  implicitHeight: Math.max(18, (issues.length === 0 ? 1 : shown) * 19
                                + (issues.length > 3 ? 15 : 0))

  Column {
    id: leftCol
    anchors.left: parent.left
    anchors.top: parent.top
    anchors.right: statusTextItem.left
    anchors.rightMargin: 12
    spacing: 3

    Text {
      visible: checks.issues.length === 0
      text: "점검 항목 없음"
      color: Theme.textDim
      font.pixelSize: 12
    }
    Repeater {
      model: checks.issues.slice(0, 3)
      delegate: Row {
        spacing: 6
        Image {
          width: 15
          height: 15
          source: "icons/status_warn.svg"
          sourceSize.width: 30
          sourceSize.height: 30
          fillMode: Image.PreserveAspectFit
        }
        Text {
          width: Math.min(implicitWidth, leftCol.width - 21)
          text: modelData.message || ""
          color: "#F59E0B"
          font.pixelSize: 12
          elide: Text.ElideRight
          ToolTip.visible: issueHover.hovered
          ToolTip.delay: 400
          ToolTip.text: modelData.text || modelData.message || ""
          HoverHandler { id: issueHover }
        }
      }
    }
    Text {
      visible: checks.issues.length > 3
      text: "… 외 " + (checks.issues.length - 3) + "건"
      color: Theme.textDim
      font.pixelSize: 11
    }
  }
  Text {
    id: statusTextItem
    anchors.right: parent.right
    anchors.top: parent.top
    width: Math.min(implicitWidth, Math.round(checks.width * 0.42))
    visible: checks.statusText.length > 0
    text: checks.statusText
    color: Theme.textDim
    font.pixelSize: 11
    elide: Text.ElideRight
    horizontalAlignment: Text.AlignRight
    ToolTip.visible: statusHover.hovered
    ToolTip.delay: 400
    ToolTip.text: checks.statusText
    HoverHandler { id: statusHover }
  }
}
