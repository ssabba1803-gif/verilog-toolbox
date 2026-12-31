import QtQuick

// 창 제어 버튼 3개(최소화·최대화/복원·종료)만 상단 오른쪽에 띄운다.
// 상단 전체를 덮는 검은 막대는 두지 않는다.
Row {
  id: controls
  objectName: "vtWindowControls"
  property bool maximized: false
  signal minimizeRequested()
  signal toggleMaximizeRequested()
  signal closeRequested()

  TitleBarButton {
    kind: "min"
    onClicked: controls.minimizeRequested()
  }
  TitleBarButton {
    kind: "max"
    maximized: controls.maximized
    onClicked: controls.toggleMaximizeRequested()
  }
  TitleBarButton {
    kind: "close"
    onClicked: controls.closeRequested()
  }
}
