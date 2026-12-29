import QtQuick
import QtQuick.Layouts

// 컴팩트 상태 한 줄: 폴더 이름 · 상태/오류 · 자동 다시 읽기 토글.
RowLayout {
  id: bar
  property var ui: ({})

  spacing: 8

  function errText() {
    if ((bar.ui.topNameError || "").length > 0) {
      return bar.ui.topNameError
    }
    return bar.ui.errorText || ""
  }

  Text {
    text: bar.ui.folderName || ""
    color: Theme.textMain
    font.pixelSize: 12
    font.bold: true
    elide: Text.ElideMiddle
    Layout.maximumWidth: 220
  }
  Text {
    Layout.fillWidth: true
    elide: Text.ElideRight
    font.pixelSize: 11
    color: bar.errText().length > 0 ? Theme.danger : Theme.textDim
    text: bar.errText().length > 0 ? bar.errText()
                                    : (bar.ui.statusText || "")
  }
  Text {
    visible: (bar.ui.warningCount || 0) > 0
    text: "경고 " + (bar.ui.warningCount || 0)
    color: Theme.warn
    font.pixelSize: 11
    font.bold: true
  }
  Text {
    text: "엑셀 자동 다시 읽기"
    color: Theme.textDim
    font.pixelSize: 11
  }
  ToggleSwitch {
    checked: bar.ui.autoReload === true
    onToggled: function (v) { topBuilder.setAutoReload(v) }
  }
}
