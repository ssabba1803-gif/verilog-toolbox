import QtQuick

// 사이드바 메뉴 옆 작은 로딩 표시: 맥동하는 LG 레드 점 + 진행 퍼센트.
Row {
  id: badge
  property var load: ({})
  spacing: 5

  Rectangle {
    id: pulse
    width: 8
    height: 8
    radius: 4
    anchors.verticalCenter: parent.verticalCenter
    color: Theme.accent
    SequentialAnimation on opacity {
      running: badge.visible
      loops: Animation.Infinite
      NumberAnimation { from: 1.0; to: 0.25; duration: 550 }
      NumberAnimation { from: 0.25; to: 1.0; duration: 550 }
    }
  }
  Text {
    anchors.verticalCenter: parent.verticalCenter
    text: (badge.load.fraction || 0) > 0
          ? Math.round(badge.load.fraction * 100) + "%" : "…"
    color: Theme.accent
    font.pixelSize: 11
    font.bold: true
  }
}
