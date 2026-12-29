import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 저장 전 확인 탭의 Excel 출력 미리보기: 수정 대기 행 + [수정 Excel 저장].
ColumnLayout {
  id: box
  signal editSaveRequested()
  Layout.fillWidth: true
  spacing: 6

  RowLayout {
    Layout.fillWidth: true
    spacing: 8
    Text {
      text: "Excel 출력 미리보기 — 수정될 su*.xlsx"
      color: Theme.textMain
      font.pixelSize: 12
      font.bold: true
    }
    Text {
      text: (topBuilder.ui.editCount || 0) + "행 · "
            + (topBuilder.ui.editedFileCount || 0) + "개 파일"
      color: Theme.textDim
      font.pixelSize: 11
    }
    Item { Layout.fillWidth: true }
    PillButton {
      visible: (topBuilder.ui.editCount || 0) > 0
      iconSource: "icons/excel_white.svg"
      text: "수정 Excel 저장 (" + (topBuilder.ui.editCount || 0) + ")"
      primary: true
      implicitHeight: 26
      onClicked: box.editSaveRequested()
    }
  }
  Text {
    visible: (topBuilder.ui.editCount || 0) === 0
    Layout.fillWidth: true
    wrapMode: Text.WordWrap
    color: Theme.textDim
    font.pixelSize: 11
    text: "수정된 행이 없습니다. [연결 점검]에서 Top Net Name / Top Type을 "
          + "고치면 여기에 원래 값 → 수정 값이 표시됩니다."
  }
  ListView {
    visible: (topBuilder.ui.editCount || 0) > 0
    Layout.fillWidth: true
    Layout.preferredHeight: Math.min(120,
        (topBuilder.ui.editCount || 0) * 34 + 6)
    clip: true
    spacing: 4
    model: topBuilder.ui.editedRows || []
    delegate: Rectangle {
      width: ListView.view.width
      height: 30
      radius: 6
      color: "#0AFFFFFF"
      function changeText() {
        var d = modelData
        return d.file + " " + d.row + "행 " + d.signal + " · Top Net "
               + (d.origNet || "(빈칸)") + " → " + (d.newNet || "(빈칸)")
               + " · Top Type " + (d.origType || "(빈칸)") + " → "
               + (d.newType || "(빈칸)")
      }
      Text {
        anchors.fill: parent
        anchors.leftMargin: 8
        anchors.rightMargin: 8
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
        font.family: Theme.mono
        font.pixelSize: 10
        color: Theme.textBody
        text: parent.changeText()
      }
    }
    ScrollBar.vertical: ScrollBar {}
  }
}
