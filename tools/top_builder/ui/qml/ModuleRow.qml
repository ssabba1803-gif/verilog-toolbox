import QtQuick
import QtQuick.Layouts
// FileList의 한 줄. 인식된 모듈이면 ×N · + 복제 · 인스턴스 이름 ·
// 자동 번호/공통 clk·rst 토글 · 한 줄 설명을 함께 보여 준다.
Rectangle {
  id: row
  property var entry: modelData
  readonly property bool ok: row.entry && row.entry.recognized === true
  readonly property int count: row.ok ? (row.entry.instanceCount || 1) : 0
  width: ListView.view ? ListView.view.width - (ListView.view.contentHeight
      > ListView.view.height ? 12 : 0) : 0
  height: row.ok ? body.implicitHeight + 20 : 42
  radius: 10
  color: "#0AFFFFFF"
  ColumnLayout {
    id: body
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.top: parent.top
    anchors.margins: 10
    spacing: 6
    RowLayout {
      Layout.fillWidth: true; spacing: 6
      Text {
        text: row.ok ? "✔" : "⛔"
        color: row.ok ? Theme.success : Theme.danger
        font.pixelSize: 13
      }
      Text {
        text: row.entry ? row.entry.fileName : ""
        color: Theme.textMain
        font.pixelSize: 12
        font.family: Theme.mono
        elide: Text.ElideMiddle
        Layout.fillWidth: true
      }
      Text {
        visible: row.ok
        text: "×" + row.count
        color: Theme.accent
        font.pixelSize: 13
        font.bold: true
      }
      PillButton {
        visible: row.ok
        text: "+ 복제"
        implicitHeight: 26
        onClicked: topBuilder.duplicateInstance(row.entry.fileName)
      }
      PillButton {
        visible: row.ok && row.count > 1
        text: "−"
        implicitHeight: 26
        onClicked: topBuilder.removeInstance(row.entry.fileName)
      }
    }
    Text {
      visible: !row.ok
      text: row.entry ? row.entry.note : ""
      color: Theme.danger
      font.pixelSize: 11
      elide: Text.ElideRight
      Layout.fillWidth: true
    }
    InstNameField {
      visible: row.ok
      Layout.fillWidth: true
      text: row.ok ? (row.entry.namesText || "") : ""
      onNameEdited: function (v) {
        topBuilder.setInstanceNames(row.entry.fileName, v)
      }
    }
    InstToggles {
      visible: row.ok
      Layout.fillWidth: true
      fileName: row.entry ? row.entry.fileName : ""
      autoNumber: row.ok && row.entry.autoNumber === true
      shareClockReset: row.ok && row.entry.shareClockReset === true
      bypass: row.ok && row.entry.bypass === true
    }
    Text {
      visible: row.ok
      text: row.ok ? (row.entry.desc || "") : ""
      color: Theme.textDim
      font.pixelSize: 10
      elide: Text.ElideRight
      Layout.fillWidth: true
    }
  }
}