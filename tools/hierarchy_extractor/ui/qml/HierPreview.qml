import QtQuick
import QtQuick.Layouts

// ④ 미리보기 탭(트리/요약/미연결/문법 검사) + 내보내기 버튼.
GlassPanel {
  id: view
  property var ui: ({})
  property int tabIndex: 0
  signal excelRequested()
  signal treeRequested()
  signal filelistRequested()
  signal syntaxRequested()

  readonly property bool hasSyntax: view.ui.hasSyntax === true

  function tabLabels() {
    var t = ["트리 보기", "요약·점검", "미연결 파일"]
    if (view.hasSyntax) { t.push("문법 검사") }
    return t
  }
  function currentText() {
    if (view.tabIndex === 0) { return "" }  // 트리 탭은 코드 영역을 쓰지 않는다
    if (view.tabIndex === 1) {
      return (view.ui.summaryLines || []).join("\n")
    }
    if (view.tabIndex === 2) {
      return (view.ui.unconnectedRows || []).join("\n")
    }
    if (view.tabIndex === 3 && view.hasSyntax) {
      return view.ui.syntaxText || ""
    }
    return ""
  }

  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 12
    spacing: 8
    HierPreviewTabs {
      Layout.fillWidth: true
      labels: view.tabLabels()
      current: view.tabIndex
      hasSyntax: view.hasSyntax
      syntaxSummary: view.ui.syntaxSummary || ""
      onTabChosen: function (index) { view.tabIndex = index }
    }
    HierTreeTab {
      visible: view.tabIndex === 0
      Layout.fillWidth: true
      Layout.fillHeight: true
      ui: view.ui
    }
    HierCodeArea {
      visible: view.tabIndex !== 0
      Layout.fillWidth: true
      Layout.fillHeight: true
      textValue: view.currentText()
      showWhenReady: true
    }
    HierExportRow {
      Layout.fillWidth: true
      onExcelRequested: view.excelRequested()
      onTreeRequested: view.treeRequested()
      onFilelistRequested: view.filelistRequested()
      onSyntaxRequested: view.syntaxRequested()
    }
  }
}
