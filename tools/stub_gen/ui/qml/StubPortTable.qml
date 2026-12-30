import QtQuick
import QtQuick.Layouts

// 출력 포트별 모드 편집 표. 자동 추정값을 그대로 두거나 직접 바꿀 수 있다.
GlassPanel {
  id: panel
  property var ui: ({})
  signal modeChosen(string port, string mode)
  signal inputChosen(string port, string input)

  // 가장 긴 폭 문자열([DATA_W-1:0] 등)이 잘리지 않을 만큼 폭 열을 넓힌다.
  readonly property int widthColW: {
    var outs = panel.ui.outputs || []
    var maxLen = 1
    for (var i = 0; i < outs.length; ++i) {
      var t = (outs[i].widthText || "1") + ""
      if (t.length > maxLen) { maxLen = t.length }
    }
    return Math.min(116, Math.max(46, Math.round(maxLen * 6.8) + 8))
  }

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
        Layout.preferredWidth: panel.widthColW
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
    Text {
      visible: (panel.ui.outputs || []).length === 0
      Layout.fillWidth: true
      Layout.fillHeight: true
      horizontalAlignment: Text.AlignHCenter
      verticalAlignment: Text.AlignVCenter
      text: "출력(output) 포트가 없습니다.\n이 모듈은 스텁 본문이 비어 있습니다."
      color: Theme.textDim
      font.pixelSize: 12
    }
    ListView {
      visible: (panel.ui.outputs || []).length > 0
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      spacing: 4
      model: panel.ui.outputs || []
      delegate: StubPortRow {
        width: ListView.view.width
        info: modelData
        widthColW: panel.widthColW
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
