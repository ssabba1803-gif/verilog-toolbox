import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 생성된 스텁 Verilog 미리보기.
GlassPanel {
  id: view
  property string codeText: ""
  property bool codeReady: false
  property string fileName: ""

  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 12
    spacing: 8
    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Text {
        text: "미리보기 — " + view.stubName()
        color: Theme.textMain
        font.pixelSize: 14
        font.bold: true
        Layout.fillWidth: true
        elide: Text.ElideRight
      }
      PillButton {
        text: "복사"
        iconSource: "icons/copy.svg"
        tip: "스텁 코드 전체 복사"
        enabled: view.codeReady
        onClicked: {
          codeEdit.selectAll()
          codeEdit.copy()
          codeEdit.deselect()
        }
      }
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

  function stubName() {
    if (view.fileName.length === 0) { return "module_stub.v" }
    var base = view.fileName.replace(/\.[^.]*$/, "")
    return base + "_stub.v"
  }
}
