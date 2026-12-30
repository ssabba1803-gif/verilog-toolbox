import QtQuick
import QtQuick.Layouts

// 파일 정보 + 클럭·리셋 선택(자동 추정값을 사용자가 바꿀 수 있다).
GlassPanel {
  id: panel
  property var ui: ({})
  signal clockChosen(string name)
  signal resetChosen(string name)
  implicitHeight: body.implicitHeight + 26

  ColumnLayout {
    id: body
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.top: parent.top
    anchors.margins: 13
    spacing: 8
    RowLayout {
      Layout.fillWidth: true
      spacing: 10
      Text {
        text: panel.ui.fileName || ""
        color: Theme.textMain
        font.family: Theme.mono
        font.pixelSize: 13
        font.bold: true
      }
      Text {
        text: panel.ui.statusText || ""
        color: Theme.textDim
        font.pixelSize: 11
        elide: Text.ElideRight
        Layout.fillWidth: true
      }
    }
    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Text {
        text: "클럭"
        color: Theme.textDim
        font.pixelSize: 11
      }
      StubDropdown {
        objectName: "stubClockDropdown"
        options: panel.ui.clockOptions || []
        value: panel.ui.clockName || ""
        tip: "1-clk FF에 쓸 클럭 입력 포트"
        Layout.preferredWidth: 168
        onChosen: function (n) { panel.clockChosen(n) }
      }
      Text {
        text: "리셋"
        color: Theme.textDim
        font.pixelSize: 11
      }
      StubDropdown {
        objectName: "stubResetDropdown"
        options: panel.ui.resetOptions || []
        value: panel.ui.resetName || ""
        tip: "비동기 리셋 입력 포트 (없음 = 리셋 없이 동작)"
        Layout.preferredWidth: 168
        onChosen: function (n) { panel.resetChosen(n) }
      }
      Text {
        text: (panel.ui.resetName || "").length === 0 ? "리셋 없음"
              : (panel.ui.resetActiveLow === true
                 ? "액티브 로우 (0에서 리셋)"
                 : "액티브 하이 (1에서 리셋)")
        color: Theme.textBody
        font.pixelSize: 11
      }
      Item { Layout.fillWidth: true }
      Rectangle {
        visible: panel.ui.apbDetected === true
        implicitHeight: 22
        implicitWidth: apbText.implicitWidth + 16
        radius: 8
        color: "#22FFFFFF"
        border.width: 1
        border.color: Theme.accent
        Text {
          id: apbText
          anchors.centerIn: parent
          text: "APB 감지 · PREADY = 1'b1"
          color: Theme.accent
          font.pixelSize: 11
          font.bold: true
        }
      }
    }
  }
}
