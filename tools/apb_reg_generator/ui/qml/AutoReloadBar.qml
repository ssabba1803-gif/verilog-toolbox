import QtQuick
import QtQuick.Layouts

// "엑셀이 바뀌면 자동 다시 읽기" 토글 + 방금 다시 읽었을 때 짧은 상태 문구.
GlassPanel {
  id: bar
  property bool autoReload: true
  property string reloadNote: ""
  signal toggled(bool value)

  implicitHeight: 44

  RowLayout {
    anchors.fill: parent
    anchors.margins: 10
    spacing: 10
    ToggleSwitch {
      checked: bar.autoReload
      onToggled: function (v) { bar.toggled(v) }
    }
    Text {
      text: "엑셀이 바뀌면 자동 다시 읽기"
      color: Theme.textBody
      font.pixelSize: 12
    }
    Text {
      text: bar.reloadNote.length > 0 ? "✓ " + bar.reloadNote : ""
      color: Theme.accent
      font.pixelSize: 12
      elide: Text.ElideRight
      Layout.fillWidth: true
    }
  }
}
