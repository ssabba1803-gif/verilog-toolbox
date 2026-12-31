import QtQuick
import QtQuick.Layouts

// 상단 한 줄: ← Hier Tree · Signal Tracer · 신호 Driver·Load 추적 · 경로 안내.
// Hier Tree에서 들어오는 하위 화면이라 경로(폴더)는 Hier Tree 것을 그대로 쓴다.
RowLayout {
  id: bar
  property var ui: ({})
  property bool showBack: true  // --popup 단일 창에서는 숨긴다
  signal backRequested()

  z: 50
  spacing: 6

  // Hier Tree 화면으로 되돌아간다(보던 폴더·결과·선택 탭은 그대로 남는다).
  Rectangle {
    objectName: "stBackButton"
    visible: bar.showBack
    implicitWidth: backRow.implicitWidth + 22
    implicitHeight: 30
    Layout.preferredHeight: 30
    Layout.alignment: Qt.AlignVCenter
    radius: Theme.radiusChip
    color: backArea.containsMouse ? "#20FFFFFF" : "#14FFFFFF"
    border.width: 1
    border.color: backArea.containsMouse ? Theme.accent : "#2A2D3D"
    Row {
      id: backRow
      anchors.centerIn: parent
      spacing: 5
      Text {
        anchors.verticalCenter: parent.verticalCenter
        text: "←"
        color: Theme.accent
        font.pixelSize: 13
        font.bold: true
      }
      Text {
        anchors.verticalCenter: parent.verticalCenter
        text: "Hier Tree"
        color: Theme.textMain
        font.pixelSize: 13
        font.bold: true
      }
    }
    MouseArea {
      id: backArea
      anchors.fill: parent
      hoverEnabled: true
      cursorShape: Qt.PointingHandCursor
      onClicked: bar.backRequested()
    }
  }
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
