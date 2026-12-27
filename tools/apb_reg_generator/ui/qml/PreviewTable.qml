import QtQuick
import QtQuick.Layouts

GlassPanel {
  id: table
  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 14
    spacing: 6

    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Text {
        text: "Address Map 미리보기"
        color: Theme.textMain
        font.pixelSize: 15
        font.bold: true
        Layout.fillWidth: true
      }
      Text {
        text: (apbReg.ui.previewCount || 0) + "개 주소"
        color: Theme.textDim
        font.pixelSize: 12
      }
    }
    RowLayout {
      Layout.fillWidth: true
      Layout.leftMargin: 6
      Layout.rightMargin: 6
      spacing: 8
      Text { text: "Addr"; color: Theme.textDim; font.pixelSize: 12
        Layout.preferredWidth: 36 }
      Text { text: "Bit/Signal"; color: Theme.textDim; font.pixelSize: 12
        Layout.fillWidth: true }
      Text { text: "DEC"; color: Theme.textDim; font.pixelSize: 12
        Layout.preferredWidth: 36; horizontalAlignment: Text.AlignRight }
      Text { text: "Reset"; color: Theme.textDim; font.pixelSize: 12
        Layout.preferredWidth: 54 }
      Text { text: "Access"; color: Theme.textDim; font.pixelSize: 12
        Layout.preferredWidth: 48; horizontalAlignment: Text.AlignHCenter }
    }
    Text {
      text: "Access 뜻 — RW: 읽고 쓰기 · RO: 읽기 전용 · "
            + "W1C: 1 쓰면 0 · RC: 읽으면 0"
      color: Theme.textDim
      font.pixelSize: 10
      elide: Text.ElideRight
      Layout.fillWidth: true
    }
    ListView {
      id: list
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      model: apbReg.previewModel
      spacing: 2
      delegate: PreviewRow { width: list.width }
    }
    Text {
      visible: (apbReg.ui.previewCount || 0) === 0
      text: "사용 중인 주소가 없습니다. Bit/Signal 열을 채워 주세요."
      color: Theme.textDim
      font.pixelSize: 13
      Layout.alignment: Qt.AlignHCenter
    }
  }
}
