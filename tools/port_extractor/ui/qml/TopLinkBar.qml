import QtQuick
import QtQuick.Layouts
import QtQuick.Dialogs

// 선택 항목: Top Verilog 파일(.v/.sv) 투입과 인스턴스 선택.
GlassPanel {
  id: bar
  property var ui: ({})
  signal topFileChosen(string path)
  signal topCleared()
  signal instanceChosen(int index)
  readonly property bool linked: (bar.ui.topPath || "").length > 0
  readonly property int instCount: bar.ui.topInstanceCount || 0
  implicitHeight: 58

  FileDialog {
    id: topDialog
    title: "Top Verilog 파일 선택 (선택)"
    nameFilters: ["Verilog (*.v *.sv)", "모든 파일 (*)"]
    onAccepted: bar.topFileChosen(selectedFile)
  }

  RowLayout {
    anchors.fill: parent
    anchors.margins: 9
    spacing: 10
    Text {
      text: "Top Verilog 파일"
      color: Theme.textBody; font.pixelSize: 12
    }
    Text {
      visible: !bar.linked
      Layout.fillWidth: true
      text: "선택 사항 — 서브 모듈을 인스턴스한 Top 파일을 넣으면 "
            + "Top Net Name · Top Type을 자동으로 채웁니다"
      color: Theme.textDim; font.pixelSize: 12; elide: Text.ElideRight
    }
    Text {
      visible: bar.linked
      text: bar.ui.topName || ""
      color: Theme.textMain; font.pixelSize: 12; elide: Text.ElideMiddle
      Layout.maximumWidth: 220
    }
    Text {
      visible: bar.linked && (bar.ui.topStatus || "").length > 0
      text: bar.ui.topStatus || ""
      color: bar.ui.topStatusWarn === true ? Theme.warn : Theme.accent
      font.pixelSize: 12
    }
    TopInstancePicker {
      visible: bar.linked && bar.instCount > 1
      items: bar.ui.topInstances || []
      currentIndex: bar.ui.topInstanceIndex || 0
      onPicked: function (index) { bar.instanceChosen(index) }
    }
    Text {
      visible: bar.linked && bar.instCount === 1
      text: (bar.ui.topInstances || [])[0] || ""
      color: Theme.textBody; font.pixelSize: 12
    }
    Item { Layout.fillWidth: true; height: 1; visible: bar.linked }
    PillButton {
      text: bar.linked ? "Top 파일 변경" : "Top 파일 선택"
      iconSource: "icons/folder_open.svg"
      tip: "Top Verilog 파일 고르기"
      onClicked: topDialog.open()
    }
    PillButton {
      visible: bar.linked
      text: "해제"
      iconSource: "icons/close.svg"
      tip: "연결한 Top 파일 해제"
      onClicked: bar.topCleared()
    }
  }
}
