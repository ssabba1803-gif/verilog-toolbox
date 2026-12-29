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
    text: "Excel 내보내기 (4시트)"
    iconSource: "icons/excel_white.svg"
    tip: "전체 계층 4시트 Excel로 내보내기"
    primary: true
    highlight: true
    onClicked: row.excelRequested()
  }
  PillButton {
    text: "트리 .txt 저장"
    iconSource: "icons/save.svg"
    tip: "계층 트리를 텍스트로 저장"
    onClicked: row.treeRequested()
  }
  PillButton {
    text: "폴더 전체 문법 검사 → .txt"
    iconSource: "icons/doc.svg"
    tip: "slang 문법 검사 결과 .txt 저장"
    onClicked: row.syntaxRequested()
  }
  Item { Layout.fillWidth: true }
}
