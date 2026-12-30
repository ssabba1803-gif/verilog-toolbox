import QtQuick
import QtQuick.Layouts

// 출력 포트 1개: 이름 · 폭 · 모드(0/1/1-clk FF/직결) · 입력 원본.
Rectangle {
  id: row
  property var info: ({})
  property var inputOptions: []
  signal modeChosen(string mode)
  signal inputChosen(string input)

  readonly property bool needsInput: info.mode === "ff"
      || info.mode === "direct"
  readonly property var modeOptions: [
    { name: "zero", label: "0 고정" },
    { name: "one", label: "1 고정" },
    { name: "ff", label: "1-clk FF" },
    { name: "direct", label: "직결" }
  ]
  height: 36
  radius: 8
  color: "#0AFFFFFF"
  border.width: 1
  border.color: Theme.borderSoft

  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 8
    anchors.rightMargin: 8
    spacing: 6
    Text {
      text: row.info.name || ""
      color: Theme.textMain
      font.family: Theme.mono
      font.pixelSize: 12
      font.bold: true
      Layout.fillWidth: true
      elide: Text.ElideRight
    }
    Text {
      text: row.info.widthText || "1"
      color: Theme.textDim
      font.family: Theme.mono
      font.pixelSize: 11
      Layout.preferredWidth: 58
      elide: Text.ElideRight
    }
    StubDropdown {
      options: row.modeOptions
      value: row.info.mode || "zero"
      tip: "이 출력 포트를 어떻게 고정할지 선택"
      Layout.preferredWidth: 104
      onChosen: function (m) { row.modeChosen(m) }
    }
    StubDropdown {
      visible: row.needsInput
      options: row.inputOptions
      value: row.info.sourceInput || ""
      tip: "FF/직결로 보낼 입력 포트"
      Layout.preferredWidth: 132
      onChosen: function (i) { row.inputChosen(i) }
    }
    Text {
      visible: !row.needsInput && row.info.apbPready === true
      text: "APB"
      color: Theme.accent
      font.pixelSize: 10
      font.bold: true
    }
  }
}
