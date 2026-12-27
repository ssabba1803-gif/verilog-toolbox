import QtQuick
import QtQuick.Layouts

// 미리보기 탭 버튼 줄 + 오른쪽 문법 검사 요약.
RowLayout {
  id: row
  property var labels: []
  property int current: 0
  property bool hasSyntax: false
  property string syntaxSummary: ""
  signal tabChosen(int index)

  spacing: 8
  Repeater {
    model: row.labels
    delegate: PillButton {
      text: modelData
      primary: row.current === index
      onClicked: row.tabChosen(index)
    }
  }
  Item { Layout.fillWidth: true }
  Text {
    visible: row.hasSyntax
    text: row.syntaxSummary
    color: Theme.accent
    font.pixelSize: 11
  }
}
