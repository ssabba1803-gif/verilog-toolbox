import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// ② Verilog 미리보기 + ③ <모듈명>_bypass.v 저장 버튼.
GlassPanel {
  id: view
  property string codeText: ""
  property bool codeReady: false
  property string outputName: ""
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
        text: "② 미리보기 — "
              + (view.outputName.length > 0 ? view.outputName + ".v"
                                            : "<모듈명>_bypass.v")
        color: Theme.textMain
        font.pixelSize: 14
        font.bold: true
        Layout.fillWidth: true
      }
      PillButton {
        text: "복사"
        enabled: view.codeReady
        onClicked: {
          codeEdit.selectAll()
          codeEdit.copy()
          codeEdit.deselect()
        }
      }
      PillButton {
        text: "③ " + (view.outputName.length > 0 ? view.outputName
                                                 : "bypass") + ".v 저장"
        primary: true
        enabled: view.codeReady
        onClicked: view.saveRequested()
      }
    }
    Text {
      visible: !view.codeReady
      text: "규칙 오류를 고치면 여기에 <모듈명>_bypass.v 미리보기가 나옵니다."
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
