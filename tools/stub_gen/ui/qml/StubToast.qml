import QtQuick
import QtQuick.Layouts

// 실행·저장 완료를 알리는 토스트: serial이 오를 때마다 잠시 떴다 사라진다.
Rectangle {
  id: toast
  objectName: "stubToast"
  property string text: ""
  property int serial: 0
  property bool ok: true
  property int holdMs: 3600
  property int shownSerial: 0

  visible: opacity > 0
  opacity: 0
  radius: Theme.radiusButton
  color: Theme.panelStrong
  border.width: 1
  border.color: toast.ok ? Theme.success : Theme.danger
  implicitWidth: Math.min(row.implicitWidth + 36, 720)
  implicitHeight: 44

  Behavior on opacity { NumberAnimation { duration: 160 } }

  function maybeShow() {
    if (toast.serial > toast.shownSerial && toast.text.length > 0) {
      toast.shownSerial = toast.serial
      toast.opacity = 1
      hideTimer.restart()
    }
  }
  onSerialChanged: toast.maybeShow()
  onTextChanged: toast.maybeShow()
  Timer {
    id: hideTimer
    interval: toast.holdMs
    onTriggered: toast.opacity = 0
  }

  RowLayout {
    id: row
    anchors.centerIn: parent
    spacing: 8
    Text {
      text: toast.ok ? "✔" : "⛔"
      color: toast.ok ? Theme.success : Theme.danger
      font.pixelSize: 14
    }
    Text {
      Layout.maximumWidth: 640
      text: toast.text
      color: Theme.textMain
      font.pixelSize: 13
      font.bold: true
      elide: Text.ElideMiddle
    }
  }
}
