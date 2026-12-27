import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// [수정 Excel 저장] 확인 창: 원본에 반영(.bak 백업) 또는 다른 이름으로 저장.
Item {
  id: overlay
  property bool opened: false
  signal saveInPlace()
  signal saveAsRequested()
  signal closed()
  visible: overlay.opened
  z: 100
  Shortcut {
    sequences: ["Escape"]; enabled: overlay.opened
    onActivated: overlay.closed()
  }
  Rectangle {
    anchors.fill: parent
    color: "#CC000000"
    MouseArea {
      anchors.fill: parent
      onClicked: overlay.closed()
    }
  }
  GlassPanel {
    anchors.centerIn: parent
    width: Math.min(overlay.width - 80, 640)
    height: body.implicitHeight + 48; strong: true
    MouseArea { anchors.fill: parent }
    ColumnLayout {
      id: body
      anchors.left: parent.left; anchors.right: parent.right
      anchors.top: parent.top; anchors.margins: 20; spacing: 10
      Text {
        text: "수정 Excel 저장"
        color: Theme.textMain; font.pixelSize: 18; font.bold: true
      }
      Text {
        Layout.fillWidth: true; wrapMode: Text.WordWrap
        color: Theme.textBody; font.pixelSize: 12
        text: "수정한 " + (topBuilder.ui.editCount || 0) + "행을 "
              + (topBuilder.ui.editedFileCount || 0) + "개 su*.xlsx 파일에 "
              + "반영합니다. 원본에 저장하면 기존 파일은 자동으로 "
              + ".bak으로 백업되고 다른 행·시트·헤더는 그대로 보존됩니다."
      }
      ListView {
        Layout.fillWidth: true
        height: Math.min(170,
            (topBuilder.ui.editedRows || []).length * 24 + 4)
        clip: true
        spacing: 2
        model: topBuilder.ui.editedRows || []
        delegate: Text {
          width: ListView.view.width; elide: Text.ElideRight
          font.family: Theme.mono; font.pixelSize: 11; color: Theme.textBody
          text: modelData.file + " " + modelData.row + "행 "
                + modelData.signal + " · Top Net "
                + (modelData.origNet || "(빈칸)") + " → "
                + (modelData.newNet || "(빈칸)") + " · Top Type "
                + (modelData.origType || "(빈칸)") + " → "
                + (modelData.newType || "(빈칸)")
        }
        ScrollBar.vertical: ScrollBar {}
      }
      RowLayout {
        Layout.fillWidth: true; spacing: 8
        PillButton {
          text: "원본에 저장 (.bak 백업)"; primary: true
          onClicked: {
            overlay.opened = false
            topBuilder.saveEditedExcel()
          }
        }
        PillButton {
          text: "다른 이름으로 저장…"
          onClicked: {
            overlay.opened = false
            overlay.saveAsRequested()
          }
        }
        Item { Layout.fillWidth: true }
        PillButton {
          text: "취소"
          onClicked: { overlay.opened = false; overlay.closed() }
        }
      }
    }
  }
}
