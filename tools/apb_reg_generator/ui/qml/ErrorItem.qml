import QtQuick
import QtQuick.Layouts

Rectangle {
  id: errRow
  required property string sheet
  required property string cell
  required property string address
  required property string cause
  required property string action
  required property string hint

  width: ListView.view.width
  height: body.implicitHeight + 22
  radius: 10
  color: "#14FFFFFF"
  border.width: 1
  border.color: "#22FFFFFF"

  ColumnLayout {
    id: body
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.top: parent.top
    anchors.margins: 11
    spacing: 3
    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Rectangle {
        radius: 6
        color: errRow.hint.indexOf("프로그램") >= 0 ? "#33FF5A5A"
            : (errRow.hint.indexOf("PC 환경") >= 0 ? "#33FFD24A"
            : "#33BFFF4A")
        implicitWidth: hintText.implicitWidth + 14
        implicitHeight: 22
        Text {
          id: hintText
          anchors.centerIn: parent
          text: errRow.hint
          color: errRow.hint.indexOf("프로그램") >= 0 ? Theme.danger
              : (errRow.hint.indexOf("PC 환경") >= 0 ? Theme.warn
              : Theme.accent)
          font.pixelSize: 11
          font.bold: true
        }
      }
      Text {
        text: "[" + errRow.sheet + "] " + errRow.cell
              + " · I2C " + errRow.address
        color: Theme.textDim
        font.pixelSize: 11
        font.family: Theme.mono
        elide: Text.ElideRight
        Layout.fillWidth: true
      }
    }
    Text {
      text: "원인: " + errRow.cause
      color: Theme.textMain
      font.pixelSize: 13
      wrapMode: Text.WordWrap
      Layout.fillWidth: true
    }
    Text {
      text: "해결: " + errRow.action
      color: Theme.textBody
      font.pixelSize: 12
      wrapMode: Text.WordWrap
      Layout.fillWidth: true
    }
  }
}
