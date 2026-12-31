import QtQuick
import QtQuick.Layouts

// ④ 미리보기 탭(트리/요약/미연결/문법 검사) + 내보내기 버튼.
GlassPanel {
  id: view
  property var ui: ({})
  property int tabIndex: 0
  signal excelRequested()
  signal treeRequested()
  signal syntaxRequested()

  readonly property bool hasSyntax: view.ui.hasSyntax === true
  readonly property int tabCount: view.hasSyntax ? 4 : 3

  // 문법 검사 탭이 사라지거나 ui가 바뀌면 보이는 탭 안으로 되돌린다.
  onHasSyntaxChanged: view.keepVisibleTab()
  onUiChanged: view.keepVisibleTab()

  function selectTab(index) {
    var i = Number(index)
    if (isNaN(i) || i < 0) { i = 0 }
    if (i >= view.tabCount) { i = view.tabCount - 1 }
    view.tabIndex = i
  }
  function keepVisibleTab() {
    if (view.tabIndex < 0 || view.tabIndex >= view.tabCount) {
      view.tabIndex = 0
    }
  }
  function currentText() {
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
      current: view.tabIndex
      hasSyntax: view.hasSyntax
      syntaxSummary: view.ui.syntaxSummary || ""
      onTabChosen: function (index) { view.selectTab(index) }
    }
    // 페이지 전환은 StackLayout이 맡는다: 트리(0) 아니면 텍스트 영역(1) 하나만 보인다.
    StackLayout {
      currentIndex: view.tabIndex === 0 ? 0 : 1
      Layout.fillWidth: true
      Layout.fillHeight: true
      HierTreeTab {
        Layout.fillWidth: true
        Layout.fillHeight: true
        ui: view.ui
      }
      HierCodeArea {
        Layout.fillWidth: true
        Layout.fillHeight: true
        textValue: view.currentText()
      }
    }
    HierExportRow {
      Layout.fillWidth: true
      onExcelRequested: view.excelRequested()
      onTreeRequested: view.treeRequested()
      onSyntaxRequested: view.syntaxRequested()
    }
  }
}
