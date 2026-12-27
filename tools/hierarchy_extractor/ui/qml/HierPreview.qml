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
    if (view.tabIndex === 1) {
      return (view.ui.summaryLines || []).join("\n")
    }
    if (view.tabIndex === 2) {
      return (view.ui.unconnectedRows || []).join("\n")
    }
    if (view.tabIndex === 3 && view.hasSyntax) {
      return view.ui.syntaxText || ""
    }
    return view.ui.treeText || ""
  }

  strong: true

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 12
    spacing: 8
    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Repeater {
        model: view.tabLabels()
        delegate: PillButton {
          text: modelData
          primary: view.tabIndex === index
          onClicked: view.tabIndex = index
        }
      }
      Item { Layout.fillWidth: true }
      Text {
        visible: view.hasSyntax
        text: view.ui.syntaxSummary || ""
        color: Theme.accent
        font.pixelSize: 11
      }
    }
    HierCodeArea {
      Layout.fillWidth: true
      Layout.fillHeight: true
      textValue: view.currentText()
      showWhenReady: true
    }
    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      PillButton {
        text: "Excel 저장 (4시트)"
        primary: true
        highlight: true
        onClicked: view.excelRequested()
      }
      PillButton {
        text: "트리 .txt 저장"
        onClicked: view.treeRequested()
      }
      PillButton {
        text: "사용 파일만 .f 저장"
        onClicked: view.filelistRequested()
      }
      PillButton {
        text: "폴더 전체 문법 검사 → .txt"
        onClicked: view.syntaxRequested()
      }
      Item { Layout.fillWidth: true }
    }
  }
}
