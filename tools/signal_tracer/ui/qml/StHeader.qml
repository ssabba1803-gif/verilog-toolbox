import QtQuick
import QtQuick.Layouts

// 상단 한 줄: Signal Tracer · 신호 Driver·Load 추적 · Hier Tree 경로 안내.
// 별도 열기 버튼 없이 Hier Tree에 지정한 경로(폴더)를 그대로 사용한다.
RowLayout {
  id: bar
  property var ui: ({})

  z: 50
  spacing: 6

  Text {
    text: "Signal Tracer"
    color: Theme.textMain
    font.pixelSize: 18
    font.bold: true
  }
  Text {
    text: "신호 Driver·Load 추적 · PPT 도형 복사"
    color: Theme.textDim
    font.pixelSize: 11
    Layout.alignment: Qt.AlignBottom
    Layout.bottomMargin: 2
    Layout.rightMargin: 4
  }
  Rectangle {
    visible: (bar.ui.sourceText || "").length > 0
    width: 8
    height: 8
    radius: 4
    color: bar.ui.usingHier === true ? Theme.success : "#6B7280"
    Layout.leftMargin: 4
    Layout.alignment: Qt.AlignVCenter
  }
  Item {
    Layout.fillWidth: true
    Layout.minimumWidth: 40
    Layout.preferredHeight: 24
    Text {
      anchors.fill: parent
      horizontalAlignment: Text.AlignRight
      verticalAlignment: Text.AlignVCenter
      text: (bar.ui.sourceText || "").length > 0
            ? (bar.ui.usingHier === true ? "Hier Tree 경로 그대로 사용 · "
               : "직접 연 폴더 · ") + bar.ui.sourceText
            : "Hier Tree에 지정한 경로(폴더)를 그대로 사용합니다"
      color: Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideMiddle
    }
  }
}
