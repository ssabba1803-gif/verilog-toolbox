import QtQuick
import QtQuick.Layouts

// 프레임리스 컴팩트 클럭/리셋 참고 경고 요약.
ColumnLayout {
  id: panel
  property int warningCount: 0
  property var warnings: []

  visible: panel.warningCount > 0
  spacing: 2

  Text {
    visible: panel.warningCount > 0
    text: "! 점검 경고 " + panel.warningCount
          + "건 — 참고용(합성·정밀 CDC 검사 아님)"
    color: Theme.warn
    font.pixelSize: 11
    font.bold: true
    Layout.fillWidth: true
  }
  Repeater {
    model: panel.warnings
    delegate: RowLayout {
      Layout.fillWidth: true
      spacing: 5
      Rectangle {
        Layout.alignment: Qt.AlignTop
        width: 14
        height: 14
        radius: 4
        color: "#33F5C451"
        Text {
          anchors.centerIn: parent
          text: "!"
          color: Theme.warn
          font.pixelSize: 10
          font.bold: true
        }
      }
      Text {
        text: modelData ? modelData.text : ""
        color: Theme.textBody
        font.pixelSize: 10
        wrapMode: Text.Wrap
        elide: Text.ElideRight
        Layout.fillWidth: true
      }
    }
  }
}
