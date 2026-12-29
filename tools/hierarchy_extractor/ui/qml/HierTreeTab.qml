import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 트리 미리보기: 표시 깊이(Max Depth) + 실시간 검색 + 폴더형 ▾/▸ 트리.
Item {
  id: tab
  property var ui: ({})

  ColumnLayout {
    anchors.fill: parent
    spacing: 6
    RowLayout {
      Layout.fillWidth: true
      spacing: 6
      Text {
        text: "표시 깊이"
        color: Theme.textDim
        font.pixelSize: 11
      }
      Repeater {
        model: tab.ui.depthOptions || []
        delegate: PillButton {
          text: modelData
          primary: index === 0 ? tab.ui.depthValue === -1
                               : tab.ui.depthValue === index
          onClicked: hierExtractor.setDisplayDepth(index === 0 ? 0 : index)
        }
      }
      Text {
        text: tab.ui.nodeCountText || ""
        color: Theme.textBody
        font.pixelSize: 11
      }
      Item { Layout.fillWidth: true }
      Text {
        visible: (tab.ui.searchText || "").length > 0
        text: "검색 일치 " + (tab.ui.searchCount || 0) + "건"
        color: Theme.accent
        font.pixelSize: 11
        font.bold: true
      }
      PillButton {
        text: ""
        iconSource: "icons/close.svg"
        tip: "검색어 지우기"
        visible: (tab.ui.searchText || "").length > 0
        onClicked: {
          searchField.text = ""
          hierExtractor.setTreeSearch("")
        }
      }
    }
    TextField {
      id: searchField
      Layout.fillWidth: true
      placeholderText: "모듈명·인스턴스명·파일명 검색…"
      placeholderTextColor: "#8A8A93"
      text: tab.ui.searchText || ""
      color: Theme.textMain
      font.pixelSize: 12
      background: Rectangle {
        color: "#0AFFFFFF"
        radius: 8
        border.width: 1
        border.color: "#30FFFFFF"
      }
      onTextEdited: hierExtractor.setTreeSearch(searchField.text)
    }
    ListView {
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      model: tab.ui.treeModel
      spacing: 1
      delegate: HierTreeRow {
        width: ListView.view.width
        rowData: ({
          "path": model.path, "depth": model.depth, "label": model.label,
          "hasChildren": model.hasChildren, "expanded": model.expanded,
          "childCount": model.childCount, "match": model.match
        })
      }
    }
  }
}
