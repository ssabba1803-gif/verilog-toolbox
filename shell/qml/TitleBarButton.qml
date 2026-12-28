import QtQuick

// 타이틀바 우측 버튼 1개 — 흰색 벡터 아이콘(최소화 · 최대화/복원 · 종료).
// 호버 색은 최소화·최대화는 은은한 다크 그레이, 종료는 LG 레드다.
Rectangle {
  id: btn
  property string kind: "min"
  property bool maximized: false
  signal clicked()
  width: 46
  height: 36
  color: mouse.containsMouse
         ? (btn.kind === "close" ? Theme.accent : "#26FFFFFF")
         : "transparent"
  Behavior on color { ColorAnimation { duration: 90 } }

  // 최소화: 가로 막대
  Rectangle {
    visible: btn.kind === "min"
    anchors.centerIn: parent
    width: 12; height: 1.6
    color: Theme.textMain
  }

  // 최대화: 네모 테두리 / 복원: 겹친 두 네모(뒤 네모는 노출 부분만)
  Item {
    visible: btn.kind === "max"
    anchors.centerIn: parent
    width: 12; height: 12
    Rectangle {
      visible: !btn.maximized
      anchors.fill: parent
      color: "transparent"
      border.width: 1.3; border.color: Theme.textMain
    }
    Rectangle {   // 앞 네모(복원)
      visible: btn.maximized
      x: 0; y: 3; width: 9; height: 9
      color: "transparent"
      border.width: 1.3; border.color: Theme.textMain
    }
    Rectangle {   // 뒤 네모 윗선
      visible: btn.maximized
      x: 3; y: 0; width: 9; height: 1.3
      color: Theme.textMain
    }
    Rectangle {   // 뒤 네모 오른쪽 선
      visible: btn.maximized
      x: 10.7; y: 0; width: 1.3; height: 9
      color: Theme.textMain
    }
  }

  // 종료: X자 두 막대
  Item {
    visible: btn.kind === "close"
    anchors.centerIn: parent
    width: 12; height: 12
    Rectangle {
      anchors.centerIn: parent
      width: 14; height: 1.5
      color: Theme.textMain; rotation: 45
    }
    Rectangle {
      anchors.centerIn: parent
      width: 14; height: 1.5
      color: Theme.textMain; rotation: -45
    }
  }

  MouseArea {
    id: mouse
    anchors.fill: parent
    hoverEnabled: true
    cursorShape: Qt.PointingHandCursor
    onClicked: btn.clicked()
  }
}
