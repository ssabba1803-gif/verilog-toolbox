import QtQuick
import QtQuick.Layouts

// 미리보기 탭 버튼 줄: 트리 보기 · 요약·점검 · 미연결 파일 (+ 문법 검사) + 오른쪽 요약.
// 버튼마다 선택 번호를 직접 넘겨 어떤 순서로 눌러도 즉시 그 탭으로 바뀐다.
RowLayout {
  id: row
  property int current: 0
  property bool hasSyntax: false
  property string syntaxSummary: ""
  signal tabChosen(int index)

  spacing: 8
  PillButton {
    objectName: "hierTabTree"
    text: "트리 보기"
    primary: row.current === 0
    onClicked: row.tabChosen(0)
  }
  PillButton {
    objectName: "hierTabSummary"
    text: "요약·점검"
    primary: row.current === 1
    onClicked: row.tabChosen(1)
  }
  PillButton {
    objectName: "hierTabUnconnected"
    text: "미연결 파일"
    primary: row.current === 2
    onClicked: row.tabChosen(2)
  }
  PillButton {
    objectName: "hierTabSyntax"
    text: "문법 검사"
    visible: row.hasSyntax
    primary: row.current === 3
    onClicked: row.tabChosen(3)
  }
  Item { Layout.fillWidth: true }
  Text {
    visible: row.hasSyntax
    text: row.syntaxSummary
    color: Theme.accent
    font.pixelSize: 11
  }
}
