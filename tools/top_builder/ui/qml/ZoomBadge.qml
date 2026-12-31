import QtQuick

// 연결도 미리보기용 작은 확대/축소 배지 (- / 100% / +). 가운데를 누르면 리셋.
Rectangle {
  id: badge
  property real zoom: 1.0
  property real minZoom: 0.25
  property real maxZoom: 4.0
  signal zoomIn()
  signal zoomOut()
  signal resetRequested()

  implicitWidth: row.implicitWidth + 12
  implicitHeight: 24
  radius: 12
  color: "#F8FAFC"
  border.width: 1
  border.color: "#CBD5E1"

  Row {
    id: row
    anchors.centerIn: parent
    spacing: 2
    Text {
      width: 20
      height: 22
      horizontalAlignment: Text.AlignHCenter
      verticalAlignment: Text.AlignVCenter
      text: "\u2212"
      font.pixelSize: 15
      color: badge.zoom <= badge.minZoom + 0.001 ? "#CBD5E1" : "#334155"
      MouseArea {
        anchors.fill: parent
        cursorShape: Qt.PointingHandCursor
        onClicked: badge.zoomOut()
      }
    }
    Text {
      width: 46
      height: 22
      horizontalAlignment: Text.AlignHCenter
      verticalAlignment: Text.AlignVCenter
      text: Math.round(badge.zoom * 100) + "%"
      font.pixelSize: 11
      color: "#334155"
      MouseArea {
        anchors.fill: parent
        cursorShape: Qt.PointingHandCursor
        onClicked: badge.resetRequested()
      }
    }
    Text {
      width: 20
      height: 22
      horizontalAlignment: Text.AlignHCenter
      verticalAlignment: Text.AlignVCenter
      text: "+"
      font.pixelSize: 15
      color: badge.zoom >= badge.maxZoom - 0.001 ? "#CBD5E1" : "#334155"
      MouseArea {
        anchors.fill: parent
        cursorShape: Qt.PointingHandCursor
        onClicked: badge.zoomIn()
      }
    }
  }
}
