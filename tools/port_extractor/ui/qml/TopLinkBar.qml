import QtQuick
import QtQuick.Layouts
import QtQuick.Dialogs

// 선택 항목: Top 연동 스위치 · Top 파일 · 인스턴스 선택(시각적으로 분리).
GlassPanel {
  id: bar
  property var ui: ({})
  signal topFileChosen(string path)
  signal topCleared()
  signal instanceChosen(int index)
  readonly property bool linked: (bar.ui.topPath || "").length > 0
  readonly property int instCount: bar.ui.topInstanceCount || 0
  implicitHeight: 60

  FileDialog {
    id: topDialog
    title: "Top Verilog 파일 선택 (선택)"
    nameFilters: ["Verilog (*.v *.sv)", "모든 파일 (*)"]
    onAccepted: bar.topFileChosen(selectedFile)
  }

  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 12; anchors.rightMargin: 10
    spacing: 10
    Row {
      spacing: 8; Layout.alignment: Qt.AlignVCenter
      Text { text: "Top 연동"; color: Theme.textBody; font.pixelSize: 13
             anchors.verticalCenter: parent.verticalCenter }
      ToggleSwitch {
        checked: bar.linked
        onToggled: function (v) {
          if (v) { topDialog.open() }
          if (!v) { bar.topCleared() }
        }
      }
    }
    Rectangle { width: 1; height: 26; color: Theme.borderMid
      Layout.alignment: Qt.AlignVCenter }
    RowLayout {
      spacing: 8; Layout.alignment: Qt.AlignVCenter
      Text { text: "Top 파일"; color: Theme.textDim; font.pixelSize: 12 }
      Rectangle {
        Layout.preferredWidth: 150; Layout.preferredHeight: 30; radius: 8
        color: "#0AFFFFFF"; border.width: 1
        border.color: bar.linked ? Theme.borderTop : Theme.borderSoft
        Text {
          anchors.fill: parent; anchors.leftMargin: 10; anchors.rightMargin: 8
          verticalAlignment: Text.AlignVCenter
          text: bar.linked ? (bar.ui.topName || "") : "선택 안 함"
          color: bar.linked ? Theme.textMain : Theme.textDim
          font.pixelSize: 12; elide: Text.ElideMiddle
        }
      }
      PillButton {
        text: bar.linked ? "변경" : "파일 선택"
        iconSource: "icons/folder_open.svg"
        tip: "Top Verilog 파일 고르기"
        onClicked: topDialog.open()
      }
    }
    Rectangle { width: 1; height: 26; color: Theme.borderMid
      Layout.alignment: Qt.AlignVCenter }
    RowLayout {
      spacing: 8; Layout.alignment: Qt.AlignVCenter
      Text { text: "인스턴스"; color: Theme.textDim; font.pixelSize: 12 }
      TopInstancePicker {
        visible: bar.linked && bar.instCount > 1
        items: bar.ui.topInstances || []
        currentIndex: bar.ui.topInstanceIndex || 0
        onPicked: function (index) { bar.instanceChosen(index) }
      }
      Text { visible: bar.linked && bar.instCount === 1
        text: (bar.ui.topInstances || [])[0] || ""
        color: Theme.textMain; font.pixelSize: 12 }
      Text { visible: !bar.linked || bar.instCount === 0; text: "—"
        color: Theme.textDim; font.pixelSize: 12 }
    }
    Item { Layout.fillWidth: true; height: 1 }
    Text {
      visible: bar.linked && (bar.ui.topStatus || "").length > 0
      text: bar.ui.topStatus || ""
      color: bar.ui.topStatusWarn === true ? Theme.warn : Theme.textBody
      font.pixelSize: 12
    }
    PillButton { visible: bar.linked; text: "해제"; iconSource: "icons/close.svg"
      tip: "연결한 Top 파일 해제"; onClicked: bar.topCleared() }
  }
}
