import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Top Verilog-2001 미리보기 탭: 복사·저장 버튼 + 내보내기 + 코드 영역.
ColumnLayout {
  id: tab
  property string codeText: ""
  property bool codeReady: false
  signal saveRequested()
  signal svgRequested()
  signal stubRequested()
  signal constraintRequested()

  spacing: 8
  RowLayout {
    Layout.fillWidth: true
    spacing: 8
    Text {
      text: "Top Verilog-2001 미리보기"
      color: Theme.textMain
      font.pixelSize: 14
      font.bold: true
      Layout.fillWidth: true
    }
    PillButton {
      text: "복사"
      iconSource: "icons/copy.svg"
      tip: "Top Verilog 전체 복사"
      enabled: tab.codeReady
      onClicked: {
        codeEdit.selectAll()
        codeEdit.copy()
        codeEdit.deselect()
      }
    }
    PillButton {
      text: ".v 저장"
      iconSource: "icons/save_white.svg"
      tip: "Top Verilog .v 파일로 저장"
      primary: true
      enabled: tab.codeReady
      onClicked: tab.saveRequested()
    }
  }
  ExportActions {
    Layout.fillWidth: true
    ready: tab.codeReady
    onSvgRequested: tab.svgRequested()
    onStubRequested: tab.stubRequested()
    onConstraintRequested: tab.constraintRequested()
  }
  Text {
    visible: !tab.codeReady
    text: "오류 없이 조립되면 여기에 Top Verilog-2001 코드가 나타납니다. "
          + "오류가 있으면 [저장 전 확인] 탭과 [연결 점검]을 보세요."
    color: Theme.textDim
    font.pixelSize: 12
    wrapMode: Text.WordWrap
    Layout.fillWidth: true
  }
  ScrollView {
    visible: tab.codeReady
    Layout.fillWidth: true
    Layout.fillHeight: true
    clip: true
    TextArea {
      id: codeEdit
      readOnly: true
      selectByMouse: true
      text: tab.codeText
      color: Theme.textBody
      selectionColor: Theme.accent
      selectedTextColor: Theme.accentDark
      font.family: Theme.mono
      font.pixelSize: 12
      wrapMode: TextEdit.NoWrap
      background: Rectangle {
        color: "#0AFFFFFF"
        radius: 10
      }
    }
  }
}
