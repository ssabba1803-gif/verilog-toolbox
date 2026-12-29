import QtQuick
import QtQuick.Layouts

// Signal Tracer 상단: 제목 + 부제 + 캐시 출처 + 캐시/폴더 열기 버튼.
RowLayout {
  id: bar
  property var ui: ({})
  signal cacheRequested()
  signal folderRequested()

  z: 50
  spacing: 8

  ColumnLayout {
    spacing: 1
    Text {
      text: "Signal Tracer"
      color: Theme.textMain
      font.pixelSize: 20
      font.bold: true
    }
    Text {
      text: "신호 Driver·Load 추적 · 미리보기 · PPT 도형 복사"
      color: Theme.accent
      font.pixelSize: 12
    }
  }
  Item { Layout.fillWidth: true }
  Text {
    visible: (bar.ui.sourceText || "").length > 0
    text: bar.ui.usingHier === true ? "Hierarchy 캐시 연동"
                                    : "직접 연 폴더"
    color: bar.ui.usingHier === true ? Theme.success : Theme.textDim
    font.pixelSize: 11
  }
  PillButton {
    text: "Hierarchy 캐시 사용"
    iconSource: "icons/refresh.svg"
    tip: "Hierarchy Extractor 캐시로 바로 시작"
    highlight: bar.ui.hierarchyAvailable === true
    enabled: bar.ui.hierarchyAvailable === true
    onClicked: bar.cacheRequested()
  }
  PillButton {
    text: "폴더 열기"
    iconSource: "icons/folder_open_white.svg"
    tip: "RTL 폴더 열기"
    primary: bar.ui.hasGraph !== true
    onClicked: bar.folderRequested()
  }
}
