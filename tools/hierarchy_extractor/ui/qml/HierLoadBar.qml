import QtQuick

// LG 레드 진행 바: 완료 구간은 비율(fraction), slang 구간은 흐르는 띠(running).
Item {
  id: bar
  property real fraction: 0
  property bool running: false
  implicitHeight: 8

  Rectangle {
    id: track
    anchors.fill: parent
    radius: 4
    color: "#22FFFFFF"
    clip: true
    Rectangle {
      height: parent.height
      radius: 4
      width: track.width * Math.max(0, Math.min(1, bar.fraction))
      color: Theme.accentStrong
    }
    Rectangle {
      id: sweep
      visible: bar.running
      width: Math.max(48, track.width * 0.28)
      height: parent.height
      radius: 4
      gradient: Gradient {
        orientation: Gradient.Horizontal
        GradientStop { position: 0.0; color: "#00E03E63" }
        GradientStop { position: 0.5; color: Theme.accent }
        GradientStop { position: 1.0; color: "#00E03E63" }
      }
      NumberAnimation {
        target: sweep
        property: "x"
        running: bar.running
        loops: Animation.Infinite
        from: -sweep.width
        to: track.width
        duration: 1150
        easing.type: Easing.InOutQuad
      }
    }
  }
}
