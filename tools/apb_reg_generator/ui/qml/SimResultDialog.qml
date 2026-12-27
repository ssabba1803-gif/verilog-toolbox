import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
  id: overlay
  property var ui: ({})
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
    width: Math.min(overlay.width - 80, 860)
    height: Math.min(overlay.height - 80, 560)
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
          text: overlay.ui.simTitle || "시뮬레이션 결과"
          color: overlay.ui.simPass === true ? Theme.success
              : (overlay.ui.simMissing === true ? Theme.warn : Theme.danger)
          font.pixelSize: 18
          font.bold: true
          Layout.fillWidth: true
        }
        PillButton {
          text: "복사"
          onClicked: apbReg.copySimLog()
        }
        PillButton {
          text: "닫기"
          onClicked: overlay.closed()
        }
      }
      TextArea {
        readOnly: true
        selectByMouse: true
        text: overlay.ui.simLog || ""
        color: Theme.textBody
        selectionColor: Theme.accent
        selectedTextColor: Theme.accentDark
        font.family: Theme.mono
        font.pixelSize: 12
        wrapMode: TextEdit.WrapAnywhere
        Layout.fillWidth: true
        Layout.fillHeight: true
        background: Rectangle {
          color: "#0AFFFFFF"
          radius: 10
        }
      }
    }
  }
}
