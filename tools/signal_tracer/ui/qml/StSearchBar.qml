import QtQuick
import QtQuick.Layouts

// 신호명 검색 + 자동완성 후보 + 그래프 요약.
GlassPanel {
  id: bar
  property var ui: ({})
  property bool pickerOpen: false
  signal togglePicker()

  implicitHeight: 88

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 10
    spacing: 5
    StGraphInfo {
      Layout.fillWidth: true
      ui: bar.ui
    }
    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      StQueryField {
        Layout.fillWidth: true
        text: bar.ui.query || ""
        onEdited: function (v) { signalTracer.setQuery(v) }
        onAccepted: function (v) { signalTracer.trace(v) }
      }
      PillButton {
        text: "추적"
        iconSource: "icons/search_white.svg"
        tip: "입력한 신호의 Driver·Load 추적"
        primary: true
        enabled: (bar.ui.query || "").trim().length > 0
        onClicked: signalTracer.trace(bar.ui.query || "")
      }
      PillButton {
        objectName: "codePickerToggle"
        text: "코드에서 선택"
        iconSource: "icons/code.svg"
        tip: "원문 코드에서 신호를 클릭해 추적"
        highlight: bar.pickerOpen
        enabled: bar.ui.hasGraph === true
        onClicked: bar.togglePicker()
      }
    }
    Item {
      Layout.fillWidth: true
      implicitHeight: 24
      clip: true
      Row {
        spacing: 6
        Repeater {
          model: bar.ui.suggestions || []
          delegate: StSuggestionChip { text: modelData }
        }
      }
    }
  }
}
