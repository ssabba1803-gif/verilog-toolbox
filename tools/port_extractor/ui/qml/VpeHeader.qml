import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts

// 상단 한 줄: 제목 · *.v → *.xlsx · 열기 · ▶ 실행(Excel 저장) · 새로고침 · Top · 저장 경로 · 설정.
RowLayout {
  id: bar
  property var ui: ({})
  property var folderUi: ({})
  property bool canSave: false
  property bool canRefresh: false
  readonly property bool folderMode: bar.ui.screen === "folder"
  readonly property bool linked: bar.folderMode
      ? (bar.folderUi.topFile || "").length > 0
      : (bar.ui.topPath || "").length > 0
  readonly property string topName: bar.folderMode
      ? bar.baseName(bar.folderUi.topFile || "") : (bar.ui.topName || "")
  readonly property var instances: bar.ui.topInstances || []
  readonly property int instCount: bar.folderMode ? 0
      : (bar.ui.topInstanceCount || 0)
  readonly property string savePath: bar.folderMode
      ? (bar.folderUi.outputDir || "") : (bar.ui.savePath || "")
  function baseName(path) {
    var s = String(path || "")
    var i = Math.max(s.lastIndexOf("/"), s.lastIndexOf("\\"))
    return i >= 0 ? s.substring(i + 1) : s
  }
  signal settingsRequested()

  z: 50
  spacing: 6

  FileDialog {
    id: fileDialog
    title: "Verilog 파일 선택"
    nameFilters: ["Verilog (*.v *.sv)", "모든 파일 (*)"]
    onAccepted: portExtractor.startPath(selectedFile)
  }
  FolderDialog {
    id: folderDialog
    title: "일괄 추출할 Verilog 폴더 선택"
    onAccepted: portExtractor.startPath(selectedFolder)
  }

  Text {
    text: "Port Ext"
    color: Theme.textMain
    font.pixelSize: 18
    font.bold: true
  }
  Text {
    text: "*.v → *.xlsx"
    color: Theme.textDim
    font.pixelSize: 11
    Layout.rightMargin: 2
    Layout.alignment: Qt.AlignBottom
    Layout.bottomMargin: 2
  }
  HeaderIconButton {
    iconSource: "icons/file.svg"
    tip: "파일 열기"
    onClicked: fileDialog.open()
  }
  HeaderIconButton {
    iconSource: "icons/folder_open.svg"
    tip: "폴더 열기"
    onClicked: folderDialog.open()
  }
  RunButton {
    objectName: "headerExportButton"
    canRun: bar.canSave
    tipText: bar.folderMode
        ? "▶ 실행: 체크한 파일 일괄 추출 · Excel 저장"
        : "▶ 실행: 포트 추출 · Excel 저장"
    onClicked: portExtractor.saveCurrent()
  }
  HeaderIconButton {
    objectName: "headerRefreshButton"
    iconSource: "icons/refresh.svg"
    tip: "새로고침"
    enabled: bar.canRefresh
    onClicked: portExtractor.refresh()
  }
  Rectangle {
    Layout.leftMargin: 4; Layout.rightMargin: 2
    width: 1; height: 18; color: Theme.borderMid
  }
  Rectangle {
    width: 8; height: 8; radius: 4
    color: bar.linked ? Theme.success : "#6B7280"
    Layout.alignment: Qt.AlignVCenter
  }
  Text {
    visible: bar.linked
    text: bar.topName
    color: Theme.textMain
    font.pixelSize: 12
    elide: Text.ElideMiddle
    Layout.maximumWidth: 96
    ToolTip.visible: topNameArea.containsMouse
    ToolTip.delay: 350
    ToolTip.text: bar.topName
    MouseArea {
      id: topNameArea
      anchors.fill: parent
      hoverEnabled: true
      acceptedButtons: Qt.NoButton
    }
  }
  TopInstancePicker {
    visible: bar.linked && bar.instCount > 0
    Layout.preferredWidth: 112
    Layout.maximumWidth: 112
    items: bar.instances
    currentIndex: bar.ui.topInstanceIndex || 0
    onPicked: function (index) { portExtractor.chooseTopInstance(index) }
  }
  Text {
    visible: !bar.linked
    text: "Top 없음"
    color: Theme.textDim
    font.pixelSize: 11
  }
  Item {
    Layout.fillWidth: true
    Layout.minimumWidth: 40
    Layout.preferredHeight: 24
    Text {
      anchors.fill: parent
      horizontalAlignment: Text.AlignRight
      verticalAlignment: Text.AlignVCenter
      text: bar.savePath
      color: Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideMiddle
    }
    MouseArea {
      id: pathArea
      anchors.fill: parent
      hoverEnabled: true
      acceptedButtons: Qt.NoButton
    }
    ToolTip.visible: pathArea.containsMouse && bar.savePath.length > 0
    ToolTip.delay: 350
    ToolTip.text: bar.savePath
  }
  PillButton { text: "설정"; tip: "define · parameter 고급 설정"
    onClicked: bar.settingsRequested() }
}
