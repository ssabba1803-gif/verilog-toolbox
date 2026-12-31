import QtQuick
import QtQuick.Layouts

// 상단 한 줄: Top Gen · 폴더 불러오기 · ▶/■ 실행 · 폴더 경로 · Top 모듈명.
RowLayout {
  id: bar
  property var ui: topBuilder.ui
  signal folderRequested()

  z: 50
  spacing: 4

  Text {
    text: "Top Gen"
    color: Theme.textMain
    font.pixelSize: 18
    font.bold: true
  }
  HeaderIconButton {
    objectName: "topOpenButton"
    iconSource: "icons/folder_open.svg"
    tip: "폴더 불러오기 (입력 su*.xlsx)"
    onClicked: bar.folderRequested()
  }
  RunStopButton {
    objectName: "topRunStopButton"
    running: bar.ui.pipelineRunning === true
    active: bar.ui.pipelineActive === true
    canRun: bar.ui.hasFolder === true
    onClicked: {
      if (bar.ui.pipelineRunning === true) { topBuilder.stopPipeline() }
      else { topBuilder.startPipeline() }
    }
  }
  // 저장 폴더(불러온 폴더) 경로는 버튼 바로 옆에 긴 경로는 가운데 생략.
  Text {
    Layout.fillWidth: true
    Layout.leftMargin: 6
    Layout.rightMargin: 6
    text: bar.ui.folderPath || ""
    color: Theme.textDim
    font.pixelSize: 11
    elide: Text.ElideMiddle
    verticalAlignment: Text.AlignVCenter
  }
  ModuleField {
    Layout.preferredWidth: 190
    Layout.minimumWidth: 110
    Layout.alignment: Qt.AlignVCenter
    text: bar.ui.topName || ""
    errorText: bar.ui.topNameError || ""
    onEdited: function (value) { topBuilder.setTopName(value) }
  }
}
