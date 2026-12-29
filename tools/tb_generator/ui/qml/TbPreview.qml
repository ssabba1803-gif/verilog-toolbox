import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// ③ 미리보기 + ④ 저장 버튼. tb_<모듈명>.v 코드를 그대로 보여 준다.
GlassPanel {
  id: view
  property string codeText: ""
  property bool codeReady: false
  property string moduleName: ""
  signal saveRequested()

  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 13
    spacing: 8
    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Text {
        text: "③ 미리보기 — tb_" + (view.moduleName || "module") + ".v"
        color: Theme.textMain
        font.pixelSize: 14
        font.bold: true
        Layout.fillWidth: true
      }
      PillButton {
        text: "복사"
        iconSource: "icons/copy.svg"
        tip: "테스트벤치 코드 전체 복사"
        enabled: view.codeReady
        onClicked: {
          codeEdit.selectAll()
          codeEdit.copy()
          codeEdit.deselect()
        }
      }
      PillButton {
        text: "④ tb_*.v 저장"
        iconSource: "icons/save_white.svg"
        tip: "테스트벤치 .v 파일로 저장"
        primary: true
        enabled: view.codeReady
        onClicked: view.saveRequested()
      }
    }
    Text {
      visible: !view.codeReady
      text: "클럭·리셋 이름을 확인하면 여기에 테스트벤치 미리보기가 나옵니다."
      color: Theme.textDim
      font.pixelSize: 12
    }
    ScrollView {
      visible: view.codeReady
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      TextArea {
        id: codeEdit
        readOnly: true
        selectByMouse: true
        text: view.codeText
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
}
