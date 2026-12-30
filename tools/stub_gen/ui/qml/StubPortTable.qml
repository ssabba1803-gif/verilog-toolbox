import QtQuick
import QtQuick.Layouts

// 출력 포트별 모드 편집 표. 자동 추정값을 그대로 두거나 직접 바꿀 수 있다.
GlassPanel {
  id: panel
  property var ui: ({})
  signal modeChosen(string port, string mode)
  signal inputChosen(string port, string input)

  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 11
    spacing: 6
    RowLayout {
      Layout.fillWidth: true
      spacing: 6
      Text {
        text: "출력 포트"
        color: Theme.textMain
        font.pixelSize: 13
        font.bold: true
        Layout.fillWidth: true
      }
      Text {
        text: "일반 0 고정 · PREADY만 1 · 비디오는 1-clk FF"
        color: Theme.textDim
        font.pixelSize: 10
      }
    }
    RowLayout {
      Layout.fillWidth: true
      Layout.leftMargin: 8
      Layout.rightMargin: 8
      spacing: 6
      Text {
        text: "포트"
        color: Theme.textDim
        font.pixelSize: 10
        Layout.fillWidth: true
      }
      Text {
        text: "폭"
        color: Theme.textDim
        font.pixelSize: 10
        Layout.preferredWidth: 58
      }
      Text {
        text: "모드"
        color: Theme.textDim
        font.pixelSize: 10
        Layout.preferredWidth: 104
      }
      Text {
        text: "입력 원본"
        color: Theme.textDim
        font.pixelSize: 10
        Layout.preferredWidth: 132
      }
    }
    ListView {
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      spacing: 4
      model: panel.ui.outputs || []
      delegate: StubPortRow {
        width: ListView.view.width
        info: modelData
        inputOptions: panel.ui.inputOptions || []
        onModeChosen: function (m) {
          panel.modeChosen(modelData.name, m)
        }
        onInputChosen: function (i) {
          panel.inputChosen(modelData.name, i)
        }
      }
    }
  }
}
