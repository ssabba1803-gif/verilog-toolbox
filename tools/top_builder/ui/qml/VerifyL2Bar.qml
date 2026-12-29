import QtQuick
import QtQuick.Dialogs
import QtQuick.Layouts

// 연결 검증 보조 동작: 외부 top.v L1 검증 · L2 walking-one TB 생성.
RowLayout {
  id: bar
  spacing: 8
  PillButton {
    text: "외부 top.v 검증"
    iconSource: "icons/external.svg"
    tip: "엑셀 기준표로 기존 top.v를 L1 왕복 검증"
    implicitHeight: 26
    enabled: topBuilder.ui.hasFolder === true
    onClicked: externalDialog.open()
  }
  PillButton {
    text: "L2 TB 생성"
    iconSource: "icons/doc.svg"
    tip: "walking-one 스텁 연결 TB(.v) 생성"
    implicitHeight: 26
    enabled: topBuilder.ui.hasFolder === true
    onClicked: tbDialog.open()
  }
  Item { Layout.fillWidth: true }
  Item {
    visible: false
    width: 0
    height: 0
    FileDialog {
      id: externalDialog
      title: "검증할 외부 top.v 선택"
      fileMode: FileDialog.OpenFile
      nameFilters: ["Verilog (*.v)"]
      onAccepted: topBuilder.verifyExternalFile(selectedFile)
    }
    FileDialog {
      id: tbDialog
      title: "L2 연결 TB 저장"
      fileMode: FileDialog.SaveFile
      defaultSuffix: "v"
      nameFilters: ["Verilog (*.v)"]
      onAccepted: topBuilder.emitL2Tb(selectedFile)
    }
  }
}
