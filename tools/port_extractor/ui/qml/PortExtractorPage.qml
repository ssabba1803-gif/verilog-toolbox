import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
  id: page
  property var ui: portExtractor.ui
  property var steps: portExtractor.steps
  property var folderUi: portExtractor.folder.ui
  property bool dragActive: false
  readonly property bool folderCanSave: page.ui.screen === "folder" &&
      page.folderUi.selectedCount > 0 && page.folderUi.busy !== true

  Backdrop { anchors.fill: parent }

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 10
    spacing: 6
    VpeHeader {
      Layout.fillWidth: true
      Layout.rightMargin: 140
      ui: page.ui
      folderUi: page.folderUi
      canSave: page.ui.canSave === true || page.folderCanSave
      canRefresh: page.ui.canRefresh === true
    }
    Item {
      Layout.fillWidth: true
      Layout.fillHeight: true
      DropCard {
        anchors.centerIn: parent
        width: Math.min(parent.width - 40, 720)
        height: Math.min(parent.height - 40, 420)
        visible: (page.ui.screen || "drop") === "drop"
        statusText: page.ui.statusText || ""
        errorText: page.ui.errorText || ""
        ui: page.ui
        onFolderChosen: function (path) { portExtractor.startPath(path) }
      }
      FolderScreen {
        anchors.fill: parent
        visible: page.ui.screen === "folder"
        ui: page.folderUi
      }
      ProgressScreen {
        anchors.fill: parent
        visible: (page.ui.screen || "drop") === "progress"
        ui: page.ui
        steps: page.steps
      }
      ResultScreen {
        anchors.fill: parent
        visible: (page.ui.screen || "drop") === "result"
        ui: page.ui
      }
    }
  }

  // 실행·저장 완료 토스트(파일 수·저장 경로 포함), 실패는 빨간 테두리.
  VpeToast {
    id: toast
    z: 85
    anchors.horizontalCenter: parent.horizontalCenter
    anchors.top: parent.top
    anchors.topMargin: 46
    text: page.ui.toastText || ""
    serial: page.ui.toastSerial || 0
    ok: page.ui.toastOk !== false
  }

  // 화면 어디에나 폴더를 드롭하면 그 폴더로 열고 저장 경로도 그 폴더가 된다.
  DropArea {
    anchors.fill: parent
    onEntered: function (drag) { page.dragActive = drag.hasUrls }
    onExited: page.dragActive = false
    onDropped: function (drop) {
      page.dragActive = false
      if (drop.hasUrls && drop.urls.length > 0) {
        portExtractor.dropPath(drop.urls[0])
      }
    }
  }
  Rectangle {
    visible: page.dragActive
    anchors.fill: parent
    z: 90
    radius: Theme.radius
    color: "#338B5CF6"
    border.width: 2
    border.color: Theme.accent
    Text {
      anchors.centerIn: parent
      text: "폴더를 놓으면 그 폴더로 열고 저장 경로가 됩니다"
      color: Theme.textMain
      font.pixelSize: 18
      font.bold: true
    }
  }

  ModuleChoiceDialog { visible: page.ui.moduleChoiceOpen === true }
}
