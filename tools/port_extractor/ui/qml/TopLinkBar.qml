import QtQuick
import QtQuick.Layouts

// 같은 폴더에서 자동 감지한 Top 파일과 인스턴스 선택(수동 스위치·해제 없음).
// Top 파일이 없으면 "Top 없음" 상태만 표기한다.
GlassPanel {
  id: bar
  property var ui: ({})
  signal instanceChosen(int index)
  readonly property bool linked: (bar.ui.topPath || "").length > 0
  readonly property int instCount: bar.ui.topInstanceCount || 0
  readonly property var instances: bar.ui.topInstances || []
  implicitHeight: 56

  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 14; anchors.rightMargin: 14
    spacing: 10

    Text {
      text: bar.ui.inputName || ""
      color: Theme.textMain; font.pixelSize: 13; font.bold: true
      elide: Text.ElideMiddle
      Layout.maximumWidth: 220
    }
    Rectangle { width: 1; height: 22; color: Theme.borderMid
      Layout.alignment: Qt.AlignVCenter }
    Row {
      spacing: 6
      Layout.alignment: Qt.AlignVCenter
      Rectangle {
        width: 8; height: 8; radius: 4
        color: bar.linked ? Theme.success : "#6B7280"
        anchors.verticalCenter: parent.verticalCenter
      }
      Text {
        text: bar.linked ? "Top 자동 감지" : "Top 없음"
        color: bar.linked ? Theme.success : Theme.textDim
        font.pixelSize: 13; font.bold: bar.linked
        anchors.verticalCenter: parent.verticalCenter
      }
    }
    Rectangle {
      visible: bar.linked
      Layout.preferredWidth: 150; Layout.preferredHeight: 30; radius: 8
      color: "#0AFFFFFF"; border.width: 1; border.color: Theme.borderTop
      Text {
        anchors.fill: parent; anchors.leftMargin: 10; anchors.rightMargin: 8
        verticalAlignment: Text.AlignVCenter
        text: bar.ui.topName || ""
        color: Theme.textMain; font.pixelSize: 12; elide: Text.ElideMiddle
      }
    }
    RowLayout {
      visible: bar.linked && bar.instCount > 0
      spacing: 8
      Layout.alignment: Qt.AlignVCenter
      Text { text: "인스턴스"; color: Theme.textDim; font.pixelSize: 12 }
      TopInstancePicker {
        implicitWidth: 150
        items: bar.instances
        currentIndex: bar.ui.topInstanceIndex || 0
        onPicked: function (index) { bar.instanceChosen(index) }
      }
    }
    Item { Layout.fillWidth: true; height: 1 }
    Text {
      visible: !bar.linked
      text: "같은 폴더에 Top 파일이 없습니다"
      color: Theme.textDim; font.pixelSize: 12
    }
  }
}
