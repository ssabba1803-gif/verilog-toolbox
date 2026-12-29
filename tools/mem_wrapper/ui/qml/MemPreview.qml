import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
// ③ 미리보기 탭(.v / .tcl / .coe / .hex) + ④ 한 번에 저장 버튼.
GlassPanel {
  id: view
  property string verilogText: ""
  property string tclText: ""
  property string coeText: ""
  property string hexText: ""
  property bool codeReady: false
  property bool hasInit: false
  property string outputName: ""
  property string tclName: ""
  property string coeName: ""
  property string hexName: ""
  property int tabIndex: 0
  signal saveRequested()
  strong: true

  function tabLabels() {
    var t = ["Verilog (.v)", "TCL (.tcl)"]
    if (view.hasInit) { t.push("COE (.coe)"); t.push("HEX (.hex)") }
    return t
  }
  function currentName() {
    if (view.tabIndex === 1) { return view.tclName || "<tcl>" }
    if (view.tabIndex === 2) { return view.coeName || "<coe>" }
    if (view.tabIndex === 3) { return view.hexName || "<hex>" }
    return view.outputName || "<모듈명>.v"
  }
  function currentText() {
    if (view.tabIndex === 1) { return view.tclText }
    if (view.tabIndex === 2) { return view.coeText }
    if (view.tabIndex === 3) { return view.hexText }
    return view.verilogText
  }
  onHasInitChanged: {
    if (!view.hasInit && view.tabIndex > 1) { view.tabIndex = 0 }
  }
  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 13
    spacing: 8
    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Repeater {
        model: view.tabLabels()
        delegate: PillButton {
          text: modelData
          primary: view.tabIndex === index
          onClicked: view.tabIndex = index
        }
      }
      Text {
        text: view.currentName()
        color: Theme.textDim; font.family: Theme.mono
        font.pixelSize: 11; elide: Text.ElideMiddle
        Layout.fillWidth: true
      }
      PillButton {
        text: "복사"; iconSource: "icons/copy.svg"
        tip: "현재 탭 코드 전체 복사"
        enabled: view.codeReady
        onClicked: codeArea.copyAll()
      }
      PillButton {
        text: "④ 래퍼 + TCL + 초기값 저장"
        iconSource: "icons/save_white.svg"
        tip: "래퍼·TCL·초기값 파일 한 번에 저장"
        primary: true; enabled: view.codeReady
        onClicked: view.saveRequested()
      }
    }
    Text {
      visible: !view.codeReady
      text: "Excel 오류를 고치면 여기에 .v / .tcl 미리보기가 나옵니다."
      color: Theme.textDim
      font.pixelSize: 12
    }
    MemCodeArea {
      id: codeArea
      Layout.fillWidth: true
      Layout.fillHeight: true
      textValue: view.currentText()
      showWhenReady: view.codeReady
    }
  }
}
