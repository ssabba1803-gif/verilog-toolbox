import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
// [맵 비교] 다이얼로그: 예전/새 Address Map을 골라 비교 결과를 보여 준다.
Item {
  id: overlay
  property var ui: apbDiffer.ui
  signal closed()
  Shortcut {
    sequences: ["Escape"]
    onActivated: overlay.closed()
  }
  Rectangle {
    anchors.fill: parent; color: "#CC000000"
    MouseArea {
      anchors.fill: parent
      onClicked: overlay.closed()
    }
  }
  GlassPanel {
    anchors.centerIn: parent
    width: Math.min(overlay.width - 60, 960)
    height: Math.min(overlay.height - 60, 680); strong: true
    MouseArea { anchors.fill: parent }
    Rectangle {
      anchors.fill: parent
      anchors.margins: 1
      radius: Theme.radius - 1
      color: "#F41A1A1F"
    }
    ColumnLayout {
      anchors.fill: parent
      anchors.margins: 18
      spacing: 10
      RowLayout {
        Layout.fillWidth: true
        spacing: 10
        Text {
          text: "맵 비교 (Register Diff)"
          color: Theme.textMain
          font.pixelSize: 18
          font.bold: true
        }
        Text {
          text: "Address Map 두 버전에서 바뀐 신호·레지스터를 한글로 보여 줍니다"
          color: Theme.textDim
          font.pixelSize: 11
          elide: Text.ElideRight
          Layout.fillWidth: true
        }
        PillButton {
          text: "요약 복사"
          enabled: overlay.ui.hasResult === true
          onClicked: apbDiffer.copySummary()
        }
        PillButton {
          text: "닫기"
          onClicked: overlay.closed()
        }
      }
      MapDiffFiles { Layout.fillWidth: true; ui: overlay.ui }
      Text {
        visible: (overlay.ui.errorText || "").length > 0
        text: overlay.ui.errorText || ""
        color: Theme.danger
        font.pixelSize: 12
        wrapMode: Text.WordWrap
        Layout.fillWidth: true
      }
      MapDiffSummary { Layout.fillWidth: true; ui: overlay.ui }
      Text {
        visible: overlay.ui.hasResult === true
                 && (overlay.ui.entryCount || 0) === 0
        text: "두 맵이 완전히 같습니다. 추가·삭제·이동·속성·리셋 변경이 없습니다."
        color: Theme.accent
        font.pixelSize: 13
      }
      ListView {
        visible: (overlay.ui.entryCount || 0) > 0
        Layout.fillWidth: true
        Layout.fillHeight: true
        clip: true
        spacing: 4
        ScrollBar.vertical: ScrollBar {}
        model: overlay.ui.entries || []
        delegate: MapDiffRow {}
      }
    }
  }
}
