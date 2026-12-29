import QtQuick
import QtQuick.Layouts

// 상단 한 줄: Signal Tracer · 신호 Driver·Load 추적 · 아이콘 2종 ·
// 지금 연결된 소스 경로. (Port Ext / Top Gen 헤더 패밀리룩)
RowLayout {
  id: bar
  property var ui: ({})
  signal cacheRequested()
  signal folderRequested()

  z: 50
  spacing: 6

  Text {
    text: "Signal Tracer"
    color: Theme.textMain
    font.pixelSize: 18
    font.bold: true
  }
  Text {
    text: "신호 Driver·Load 추적 · PPT 도형 복사"
    color: Theme.textDim
    font.pixelSize: 11
    Layout.alignment: Qt.AlignBottom
    Layout.bottomMargin: 2
    Layout.rightMargin: 4
  }
  HeaderIconButton {
    objectName: "stCacheButton"
    iconSource: "icons/refresh.svg"
    tip: "Hierarchy Extractor 캐시로 바로 시작"
    enabled: bar.ui.hierarchyAvailable === true
    onClicked: bar.cacheRequested()
  }
  HeaderIconButton {
    objectName: "stFolderButton"
    iconSource: "icons/folder_open.svg"
    tip: "RTL 폴더 열기"
    onClicked: bar.folderRequested()
  }
  Rectangle {
    visible: (bar.ui.sourceText || "").length > 0
    width: 8
    height: 8
    radius: 4
    color: bar.ui.usingHier === true ? Theme.success : "#6B7280"
    Layout.leftMargin: 4
    Layout.alignment: Qt.AlignVCenter
  }
  Item {
    Layout.fillWidth: true
    Layout.minimumWidth: 40
    Layout.preferredHeight: 24
    Text {
      anchors.fill: parent
      horizontalAlignment: Text.AlignRight
      verticalAlignment: Text.AlignVCenter
      text: (bar.ui.sourceText || "").length > 0
            ? (bar.ui.usingHier === true ? "Hierarchy 캐시 · "
               : "직접 연 폴더 · ") + bar.ui.sourceText
            : ""
      color: Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideMiddle
    }
  }
}
