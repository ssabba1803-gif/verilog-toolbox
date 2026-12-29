import QtQuick
import QtQuick.Layouts

// 연결 점검 헤더: 건수 배지 + 필터(전체/미연결/연결 오류) + 되돌리기·저장.
ColumnLayout {
  id: head
  signal saveRequested()
  Layout.fillWidth: true
  spacing: 6

  RowLayout {
    Layout.fillWidth: true
    spacing: 8
    Text {
      text: "연결 점검"
      color: Theme.textMain
      font.pixelSize: 14
      font.bold: true
    }
    Rectangle {
      visible: (topBuilder.ui.unconnectedCount || 0) > 0
      radius: 8
      implicitHeight: 22
      implicitWidth: warnText.implicitWidth + 14
      color: "#33FFD24A"
      Text {
        id: warnText
        anchors.centerIn: parent
        text: "미연결 " + (topBuilder.ui.unconnectedCount || 0)
        color: Theme.warn
        font.pixelSize: 11
        font.bold: true
      }
    }
    Rectangle {
      visible: (topBuilder.ui.checkErrorCount || 0) > 0
      radius: 8
      implicitHeight: 22
      implicitWidth: errText.implicitWidth + 14
      color: "#33EF4444"
      Text {
        id: errText
        anchors.centerIn: parent
        text: "연결 오류 " + (topBuilder.ui.checkErrorCount || 0)
        color: Theme.danger
        font.pixelSize: 11
        font.bold: true
      }
    }
    Text {
      visible: topBuilder.ui.connectionClean === true
      text: "✔ 모두 정상"
      color: Theme.success
      font.pixelSize: 11
      font.bold: true
    }
    Item { Layout.fillWidth: true }
    PillButton {
      visible: (topBuilder.ui.editCount || 0) > 0
      text: "되돌리기"
      iconSource: "icons/undo.svg"
      tip: "편집한 연결을 모두 되돌리기"
      implicitHeight: 28
      onClicked: topBuilder.discardEdits()
    }
    PillButton {
      visible: (topBuilder.ui.editCount || 0) > 0
      text: "수정 Excel 저장 (" + (topBuilder.ui.editCount || 0) + ")"
      iconSource: "icons/excel_white.svg"
      tip: "편집 내용을 원본 Excel에 반영"
      primary: true
      implicitHeight: 28
      onClicked: head.saveRequested()
    }
  }
}
