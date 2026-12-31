import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
  id: page
  property var ui: topBuilder.ui

  Backdrop { anchors.fill: parent }

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 10
    spacing: 6

    TopHeader {
      Layout.fillWidth: true
      Layout.rightMargin: 140
      onFolderRequested: dialogs.openFolder()
    }
    FolderBar {
      Layout.fillWidth: true
      visible: page.ui.hasFolder === true
      ui: page.ui
    }
    EmptyState {
      visible: page.ui.hasFolder !== true
      Layout.fillWidth: true
      Layout.fillHeight: true
      statusText: page.ui.statusText || ""
      errorText: page.ui.errorText || ""
      onFolderChosen: function (path) { topBuilder.openFolder(path) }
      onFolderRequested: dialogs.openFolder()
    }
    Workspace {
      visible: page.ui.hasFolder === true
      Layout.fillWidth: true
      Layout.fillHeight: true
    }
    StatusBadge {
      visible: page.ui.hasFolder === true
               && (page.ui.errorText || "").length > 0
      kind: "error"
      label: page.ui.errorText || ""
      Layout.fillWidth: true
    }
  }
  // 완료/실패 알림 토스트: 불러오기·실행·저장 결과를 눈에 띄게 알린다.
  Rectangle {
    id: toast
    property string shown: ""
    anchors.horizontalCenter: parent.horizontalCenter
    anchors.top: parent.top
    anchors.topMargin: 52
    width: Math.min(parent.width - 80, toastText.implicitWidth + 36)
    height: Math.max(34, toastText.implicitHeight + 16)
    radius: 17
    z: 300
    visible: opacity > 0
    opacity: 0
    color: (page.ui.noticeKind || "ok") === "error" ? "#B91C1C" : "#0F766E"
    border.width: 1
    border.color: (page.ui.noticeKind || "ok") === "error" ? "#FCA5A5"
                                                          : "#5EEAD4"
    Text {
      id: toastText
      anchors.centerIn: parent
      width: Math.min(implicitWidth, toast.width - 28)
      text: page.ui.noticeText || ""
      color: "#FFFFFF"
      font.pixelSize: 12
      font.bold: true
      horizontalAlignment: Text.AlignHCenter
      wrapMode: Text.Wrap
    }
    Connections {
      target: page
      function onUiChanged() {
        const t = page.ui.noticeText || ""
        if (t.length === 0 || t === toast.shown) { return }
        toast.shown = t
        toast.opacity = 1
        hideTimer.restart()
      }
    }
    Timer {
      id: hideTimer
      interval: 6000
      onTriggered: toast.opacity = 0
    }
    Behavior on opacity { NumberAnimation { duration: 160 } }
  }
  AppDialogs { id: dialogs }
  DropArea {
    anchors.fill: parent
    onDropped: function (drop) {
      if (drop.hasUrls && drop.urls.length > 0) {
        topBuilder.openFolder(drop.urls[0])
      }
    }
  }
}
