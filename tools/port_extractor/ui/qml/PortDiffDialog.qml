import QtQuick
import QtQuick.Layouts

Item {
  id: overlay
  signal closed()

  Shortcut {
    sequences: ["Escape"]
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
    width: Math.min(overlay.width - 80, 940)
    height: Math.min(overlay.height - 80, 600)
    strong: true

    MouseArea { anchors.fill: parent }

    ColumnLayout {
      anchors.fill: parent
      anchors.margins: 20
      spacing: 10

      RowLayout {
        Layout.fillWidth: true
        spacing: 10
        Text {
          text: "RTL 버전 비교 (Port Diff)"
          color: Theme.textMain
          font.pixelSize: 18
          font.bold: true
          Layout.fillWidth: true
        }
        PillButton {
          text: "닫기"
          onClicked: overlay.closed()
        }
      }

      PortDiffControls { Layout.fillWidth: true }
      PortDiffTable {
        Layout.fillWidth: true
        Layout.fillHeight: true
      }
    }
  }
}
