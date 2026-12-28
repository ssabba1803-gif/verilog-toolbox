import QtQuick
import QtQuick.Layouts

// 내보내기 버튼 3종: Excel(4시트) · 트리 .txt · 문법 검사 .txt.
RowLayout {
  id: row
  signal excelRequested()
  signal treeRequested()
  signal syntaxRequested()

  spacing: 8
  PillButton {
    text: "Excel 저장 (4시트)"
    primary: true
    highlight: true
    onClicked: row.excelRequested()
  }
  PillButton {
    text: "트리 .txt 저장"
    onClicked: row.treeRequested()
  }
  PillButton {
    text: "폴더 전체 문법 검사 → .txt"
    onClicked: row.syntaxRequested()
  }
  Item { Layout.fillWidth: true }
}
