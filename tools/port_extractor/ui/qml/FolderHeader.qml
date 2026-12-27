import QtQuick
import QtQuick.Layouts

// 폴더 일괄 추출 상단: 폴더 이름 + 인식/제외 개수 + 스캔 오류.
ColumnLayout {
  id: head
  property var ui: ({})

  Layout.fillWidth: true
  spacing: 6

  RowLayout {
    Layout.fillWidth: true
    spacing: 10
    Text {
      text: head.ui.folderName || "폴더"
      color: Theme.textMain
      font.pixelSize: 18
      font.bold: true
      elide: Text.ElideMiddle
      Layout.fillWidth: true
    }
    StatusBadge {
      kind: "ok"
      label: "인식 " + (head.ui.recognizedCount || 0) + "개"
    }
    StatusBadge {
      kind: "skipped"
      label: "제외 " + (head.ui.ignoredCount || 0) + "개"
    }
  }
  Text {
    visible: (head.ui.errorText || "").length > 0
    Layout.fillWidth: true
    text: head.ui.errorText || ""
    color: Theme.danger
    font.pixelSize: 13
    wrapMode: Text.Wrap
  }
}
