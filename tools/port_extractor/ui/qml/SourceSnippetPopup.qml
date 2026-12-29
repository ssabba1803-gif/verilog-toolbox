import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 점검 셀을 눌렀을 때 해당 줄 중심으로 보여 주는 읽기 전용 소스 팝업.
Popup {
  id: pop
  property var snippet: ({})
  property bool shown: false
  readonly property string monoFont: Qt.platform.os === "windows"
      ? "Consolas" : "DejaVu Sans Mono"

  width: 420
  height: Math.min(430, 116 + Math.max(1, (snippet.lines || []).length) * 20)
  x: 0; y: 64
  modal: true; focus: true; padding: 0
  closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
  onShownChanged: {
    if (shown) {
      pop.x = pop.placeX(); pop.open(); Qt.callLater(code.centerHit)
    } else { pop.close() }
  }
  function placeX() {
    if (!parent) { return 0 }
    var origin = parent.mapToItem(null, 0, 0).x
    var total = Overlay.overlay ? Overlay.overlay.width : 1320
    var right = parent.width + 10
    var limit = total - width - 12 - origin
    return Math.max(8, Math.min(right, Math.max(8, limit)))
  }
  onClosed: { if (pop.shown) { pop.shown = false } }
  background: Rectangle {
    color: Theme.panelStrong
    radius: Theme.radius
    border.width: 1
    border.color: Theme.accentStrong
  }
  contentItem: ColumnLayout {
    anchors.fill: parent
    anchors.margins: 14
    spacing: 8
    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Text { text: "점검 소스"; color: Theme.textDim; font.pixelSize: 12 }
      Text {
        Layout.fillWidth: true
        text: (pop.snippet.title || "") + "  ·  "
              + (pop.snippet.fileBase || "")
        color: Theme.textMain; font.pixelSize: 14; font.bold: true
        elide: Text.ElideRight
      }
      Rectangle {
        width: 26; height: 26; radius: 8
        color: closeArea.containsMouse ? "#22FFFFFF" : "transparent"
        Text {
          anchors.centerIn: parent; text: "×"
          color: Theme.textBody; font.pixelSize: 18
        }
        MouseArea {
          id: closeArea
          anchors.fill: parent
          hoverEnabled: true
          cursorShape: Qt.PointingHandCursor
          onClicked: pop.close()
        }
      }
    }
    Rectangle { Layout.fillWidth: true; height: 1; color: Theme.borderMid }
    Text {
      visible: pop.snippet.ok !== true
      Layout.fillWidth: true; Layout.fillHeight: true
      text: pop.snippet.error || "소스를 불러올 수 없습니다."
      color: Theme.warn; font.pixelSize: 13; wrapMode: Text.Wrap
    }
    SourceCodeView {
      id: code
      visible: pop.snippet.ok === true
      Layout.fillWidth: true; Layout.fillHeight: true
      lines: pop.snippet.lines || []
      firstHit: pop.snippet.firstHit || 0
      monoFont: pop.monoFont
    }
    Text {
      Layout.fillWidth: true
      text: "읽기 전용 · 점검에 해당하는 줄을 강조 표시합니다"
      color: Theme.textDim; font.pixelSize: 11
    }
  }
}
