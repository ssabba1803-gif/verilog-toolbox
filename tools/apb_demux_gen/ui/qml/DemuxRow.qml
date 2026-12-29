import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 표 한 행: 상태 ✓/△! · SubTop · Algorithm · BASE · END · Define · 사유.
Rectangle {
  id: row
  property var rowData: ({})
  signal clicked()

  height: 31
  radius: 8
  color: row.rowData.selected === true ? "#241C3A"
      : (area.containsMouse ? "#1F2130" : "transparent")
  border.width: row.rowData.selected === true ? 1 : 0
  border.color: Theme.accentStrong

  MouseArea {
    id: area
    anchors.fill: parent
    hoverEnabled: true
    cursorShape: Qt.PointingHandCursor
    onClicked: row.clicked()
  }

  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 8
    anchors.rightMargin: 8
    spacing: 0

    Item {
      Layout.preferredWidth: 34
      Layout.preferredHeight: 18
      Image {
        anchors.verticalCenter: parent.verticalCenter
        width: 16
        height: 16
        source: row.rowData.ok === true ? "icons/status_ok.svg"
                                     : "icons/status_warn.svg"
        sourceSize.width: 32
        sourceSize.height: 32
        fillMode: Image.PreserveAspectFit
      }
    }
    Item {
      Layout.preferredWidth: 110
      Layout.preferredHeight: 18
      Rectangle {
        id: badge
        visible: row.rowData.common === true
                 || row.rowData.multi === true
        anchors.left: parent.left
        anchors.verticalCenter: parent.verticalCenter
        width: badgeText.implicitWidth + 8
        height: 15
        radius: 4
        color: row.rowData.common === true ? "#3B2F63" : "#23324A"
        Text {
          id: badgeText
          anchors.centerIn: parent
          text: row.rowData.common === true ? "공통" : "다중"
          color: row.rowData.common === true ? "#B69CFF" : "#7AA2F7"
          font.pixelSize: 9
          font.bold: true
        }
      }
      Text {
        anchors.left: badge.visible ? badge.right : parent.left
        anchors.leftMargin: badge.visible ? 3 : 0
        anchors.right: parent.right
        anchors.verticalCenter: parent.verticalCenter
        text: row.rowData.subTop || ""
        color: Theme.textMain
        font.pixelSize: 12
        elide: Text.ElideRight
      }
      HoverHandler { id: subHover }
      ToolTip.visible: subHover.hovered
      ToolTip.delay: 400
      ToolTip.text: row.rowData.scopeText || ""
    }
    Text {
      Layout.preferredWidth: 66
      text: row.rowData.algorithm || ""
      color: Theme.textMain
      font.pixelSize: 12
      elide: Text.ElideRight
    }
    Text {
      Layout.preferredWidth: 56
      text: row.rowData.base || ""
      color: "#7AA2F7"
      font.pixelSize: 12
      elide: Text.ElideRight
    }
    Text {
      Layout.preferredWidth: 56
      text: row.rowData.end || ""
      color: "#7AA2F7"
      font.pixelSize: 12
      elide: Text.ElideRight
    }
    Text {
      Layout.fillWidth: true
      Layout.minimumWidth: 90
      text: row.rowData.defineText || ""
      color: Theme.textBody
      font.pixelSize: 11
      elide: Text.ElideRight
    }
    Text {
      visible: row.width > 470
      Layout.preferredWidth: 58
      horizontalAlignment: Text.AlignLeft
      text: row.rowData.note || ""
      color: "#F59E0B"
      font.pixelSize: 10
      elide: Text.ElideRight
    }
  }
}
