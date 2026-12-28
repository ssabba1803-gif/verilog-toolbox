import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 신호명 검색 + 자동완성 후보 + 그래프 요약.
GlassPanel {
  id: bar
  property var ui: ({})
  property bool pickerOpen: false
  signal togglePicker()

  implicitHeight: 84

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
      TextField {
        id: queryField
        Layout.fillWidth: true
        placeholderText: "신호명 검색 (비트 슬라이스 포함 예: irq_pending[3:0])"
        placeholderTextColor: "#8A8A93"
        text: bar.ui.query || ""
        color: Theme.textMain
        font.pixelSize: 13
        background: Rectangle {
          color: "#0AFFFFFF"
          radius: 8
          border.width: 1
          border.color: "#30FFFFFF"
        }
        onTextEdited: signalTracer.setQuery(queryField.text)
        onAccepted: signalTracer.trace(queryField.text)
      }
      PillButton {
        text: "추적"
        primary: true
        enabled: (queryField.text || "").trim().length > 0
        onClicked: signalTracer.trace(queryField.text)
      }
      PillButton {
        objectName: "codePickerToggle"
        text: "코드에서 선택"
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
