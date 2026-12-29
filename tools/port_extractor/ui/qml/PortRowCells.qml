import QtQuick
import QtQuick.Layouts

// PortRow의 열 배치(방향 색 · 점검 칩 · 상태 표시).
RowLayout {
  id: cells
  property var host: null

  anchors.leftMargin: 4
  anchors.rightMargin: 6
  spacing: 5

  Rectangle {
    width: 18; height: 18; radius: 5
    border.color: "#66FFFFFF"
    color: cells.host.selected ? Theme.accent : "transparent"
    MouseArea {
      anchors.fill: parent
      cursorShape: Qt.PointingHandCursor
      onClicked: cells.host.toggled()
    }
  }
  Item {
    Layout.preferredWidth: 14; Layout.preferredHeight: 18
    Text {
      anchors.centerIn: parent
      visible: cells.host.canExpand
      text: cells.host.expanded ? "▾" : "▸"
      color: cells.host.expanded ? Theme.accent : Theme.textBody
      font.pixelSize: 13
    }
    MouseArea {
      anchors.fill: parent
      enabled: cells.host.canExpand
      cursorShape: Qt.PointingHandCursor
      onClicked: cells.host.expandToggled()
    }
  }
  Text {
    text: cells.host.direction
    color: Theme.dirColor(cells.host.direction)
    font.pixelSize: 12; font.bold: true
    Layout.preferredWidth: 44; elide: Text.ElideRight
  }
  Text {
    text: cells.host.bitDepth; font.pixelSize: 12
    color: cells.host.widthKnown ? Theme.textMain : Theme.warn
    Layout.preferredWidth: 38; elide: Text.ElideRight
  }
  Text {
    text: cells.host.name; font.pixelSize: 12
    color: cells.host.active ? Theme.accent : Theme.textMain
    font.bold: cells.host.active
    Layout.fillWidth: true; elide: Text.ElideRight
  }
  Text {
    text: cells.host.topNet; color: Theme.textBody; font.pixelSize: 12
    Layout.preferredWidth: 70; elide: Text.ElideRight
  }
  Text {
    text: cells.host.topType; color: Theme.textBody; font.pixelSize: 12
    Layout.preferredWidth: 42; elide: Text.ElideRight
  }
  Text {
    text: cells.host.connectedTo; color: Theme.textBody; font.pixelSize: 12
    Layout.preferredWidth: 64; elide: Text.ElideRight
  }
  Item {
    Layout.preferredWidth: 132; Layout.fillHeight: true
    Text {
      anchors.fill: parent; verticalAlignment: Text.AlignVCenter
      text: cells.host.checkLabel; color: Theme.warn; font.pixelSize: 12
      elide: Text.ElideRight
    }
    MouseArea {
      anchors.fill: parent
      enabled: cells.host.checkLabel.length > 0
      cursorShape: Qt.PointingHandCursor
      onClicked: cells.host.checkClicked()
    }
  }
  Image {
    // VS Code 스타일 상태 아이콘: 정상 = 얇은 선 체크, 비정상 = 삼각 느낌표
    source: cells.host.issue ? "icons/status_warn.svg"
                             : "icons/status_ok.svg"
    width: 14; height: 14
    sourceSize.width: 28; sourceSize.height: 28
    smooth: true
    Layout.preferredWidth: 14
    Layout.alignment: Qt.AlignVCenter
  }
}
