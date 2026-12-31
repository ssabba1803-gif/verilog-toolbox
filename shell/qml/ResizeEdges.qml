import QtQuick
import QtQuick.Window

// 프레임리스 창 가장자리 리사이즈 그립(4변 + 4모서리).
// disabled(최대화 상태)면 그립을 끄고 내용 위로 마우스가 지나가게 한다.
Item {
  id: grips
  property bool disabled: false
  property int topGap: 0   // 좌우 그립은 이 높이 아래에서만 (타이틀바 버튼 보호)
  // disabled면 그립 자체를 꺼 Qt 입력·커서를 가로채지 않게 한다.
  enabled: !disabled
  function begin(edges) {
    if (grips.disabled) { return }
    Window.window.startSystemResize(edges)
  }

  MouseArea {   // 왼쪽
    x: 0
    y: grips.topGap
    width: 5
    height: parent.height - grips.topGap - 6
    cursorShape: Qt.SizeHorCursor
    onPressed: grips.begin(Qt.LeftEdge)
  }
  MouseArea {   // 오른쪽
    x: parent.width - 5
    y: grips.topGap
    width: 5
    height: parent.height - grips.topGap - 6
    cursorShape: Qt.SizeHorCursor
    onPressed: grips.begin(Qt.RightEdge)
  }
  MouseArea {   // 위
    x: 6
    y: 0
    width: parent.width - 12
    height: 4
    cursorShape: Qt.SizeVerCursor
    onPressed: grips.begin(Qt.TopEdge)
  }
  MouseArea {   // 아래
    x: 6
    y: parent.height - 5
    width: parent.width - 12
    height: 5
    cursorShape: Qt.SizeVerCursor
    onPressed: grips.begin(Qt.BottomEdge)
  }
  MouseArea {   // 좌상
    x: 0
    y: 0
    width: 8
    height: 8
    cursorShape: Qt.SizeFDiagCursor
    onPressed: grips.begin(Qt.LeftEdge | Qt.TopEdge)
  }
  MouseArea {   // 우상
    x: parent.width - 8
    y: 0
    width: 8
    height: 8
    cursorShape: Qt.SizeBDiagCursor
    onPressed: grips.begin(Qt.RightEdge | Qt.TopEdge)
  }
  MouseArea {   // 좌하
    x: 0
    y: parent.height - 8
    width: 8
    height: 8
    cursorShape: Qt.SizeBDiagCursor
    onPressed: grips.begin(Qt.LeftEdge | Qt.BottomEdge)
  }
  MouseArea {   // 우하
    x: parent.width - 8
    y: parent.height - 8
    width: 8
    height: 8
    cursorShape: Qt.SizeFDiagCursor
    onPressed: grips.begin(Qt.RightEdge | Qt.BottomEdge)
  }
}
