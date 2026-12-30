import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 출력 포트 1개: 이름 · 폭 · 모드(0/1/1-clk FF/직결) · 입력 원본.
Rectangle {
  id: row
  property var info: ({})
  property var inputOptions: []
  property int widthColW: 58
  signal modeChosen(string mode)
  signal inputChosen(string input)

  readonly property bool needsInput: info.mode === "ff"
      || info.mode === "direct"
  readonly property string widthText: (info.widthText || "1") + ""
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
      id: widthLabel
      text: row.widthText
      color: Theme.textDim
      font.family: Theme.mono
      font.pixelSize: 11
      verticalAlignment: Text.AlignVCenter
      Layout.preferredWidth: row.widthColW
      elide: Text.ElideRight
      MouseArea {
        id: widthArea
        anchors.fill: parent
        hoverEnabled: true
        acceptedButtons: Qt.NoButton
      }
      ToolTip.visible: widthArea.containsMouse
      ToolTip.delay: 400
      ToolTip.text: row.widthTip()
    }
    StubDropdown {
      options: row.modeOptions
      value: row.info.mode || "zero"
      tip: "이 출력 포트를 어떻게 고정할지 선택"
      Layout.preferredWidth: 104
      onChosen: function (m) { row.modeChosen(m) }
    }
    // 입력 원본 열은 항상 같은 폭을 차지해 모든 행의 열이 맞춰진다.
    Item {
      Layout.preferredWidth: 132
      Layout.fillHeight: true
      StubDropdown {
        visible: row.needsInput
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.verticalCenter: parent.verticalCenter
        options: row.inputOptions
        value: row.info.sourceInput || ""
        tip: "FF/직결로 보낼 입력 포트"
        onChosen: function (i) { row.inputChosen(i) }
      }
      Text {
        visible: !row.needsInput && row.info.apbPready === true
        anchors.left: parent.left
        anchors.leftMargin: 2
        anchors.verticalCenter: parent.verticalCenter
        text: "APB · PREADY=1"
        color: Theme.accent
        font.pixelSize: 10
        font.bold: true
      }
      Text {
        visible: !row.needsInput && row.info.apbPready !== true
            && row.info.apbData === true
        anchors.left: parent.left
        anchors.leftMargin: 2
        anchors.verticalCenter: parent.verticalCenter
        text: "APB · 데이터=0"
        color: Theme.textDim
        font.pixelSize: 10
      }
    }
  }

  function widthTip() {
    const bits = row.info.widthBits
    if (bits > 0) { return "폭 " + row.widthText + " · " + bits + " bit" }
    return "폭 " + row.widthText + " · 파라미터 폭"
  }
}
