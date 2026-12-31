import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 상단 한 줄: Stub Gen · *.v → *_stub.v · 열기 · ▶ 실행 · 저장 ·
// 저장 대상 경로(버튼 바로 옆, 가운데 생략) · 모듈명.
RowLayout {
  id: bar
  property var ui: ({})
  signal openRequested()
  signal runRequested()
  signal saveRequested()

  z: 50
  spacing: 4

  Text {
    text: "Stub Gen"
    color: Theme.textMain
    font.pixelSize: 18
    font.bold: true
  }
  Text {
    visible: bar.width > 700
    text: "*.v → *_stub.v"
    color: Theme.textDim
    font.pixelSize: 11
    Layout.alignment: Qt.AlignBottom
    Layout.bottomMargin: 2
    Layout.rightMargin: 2
  }
  HeaderIconButton {
    objectName: "stubOpenButton"
    iconSource: "icons/file.svg"
    tip: "Verilog(.v) 모듈 파일 열기"
    onClicked: bar.openRequested()
  }
  // ▶ 실행: 스텁 코드를 다시 만들고 원본명_stub.v로 저장.
  Rectangle {
    id: runBtn
    objectName: "stubRunButton"
    readonly property bool canRun: bar.ui.hasFile === true
    width: 34
    height: 30
    radius: Theme.radiusButton
    color: !runBtn.canRun ? "#4C3B86"
        : (runArea.pressed ? Theme.accentPressed
           : (runArea.containsMouse ? Theme.accentHover
                                    : Theme.accentStrong))
    border.width: 1
    border.color: Theme.accent
    opacity: runBtn.canRun ? 1.0 : 0.55
    Behavior on color { ColorAnimation { duration: 90 } }
    ToolTip.visible: runArea.containsMouse
    ToolTip.delay: 350
    ToolTip.text: "▶ 실행: 스텁 생성 → 원본명_stub.v 저장"
    Image {
      anchors.centerIn: parent
      width: 16
      height: 16
      source: "icons/play_white.svg"
      sourceSize.width: 32
      sourceSize.height: 32
      smooth: true
    }
    MouseArea {
      id: runArea
      anchors.fill: parent
      hoverEnabled: true
      enabled: runBtn.canRun
      cursorShape: Qt.PointingHandCursor
      onClicked: bar.runRequested()
    }
  }
  Rectangle {
    width: 1
    height: 16
    color: Theme.borderMid
    Layout.leftMargin: 2
    Layout.rightMargin: 2
  }
  HeaderIconButton {
    objectName: "stubSaveButton"
    iconSource: "icons/save_white.svg"
    tip: "다른 이름으로 스텁 .v 저장"
    enabled: bar.ui.codeReady === true
    onClicked: bar.saveRequested()
  }
  // 저장 대상 경로(원본 옆 <원본명>_stub.v, 저장 뒤에는 저장한 파일):
  // 헤더 오른쪽 끝이 아니라 저장 버튼 바로 옆에 둔다.
  Item {
    objectName: "stubSavePath"
    Layout.fillWidth: true
    Layout.minimumWidth: 60
    Layout.leftMargin: 6
    Layout.preferredHeight: 24
    Text {
      anchors.fill: parent
      horizontalAlignment: Text.AlignLeft
      verticalAlignment: Text.AlignVCenter
      text: bar.ui.savePath || ""
      color: Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideMiddle
    }
  }
  Text {
    text: bar.ui.moduleName || ""
    color: Theme.accent
    font.family: Theme.mono
    font.pixelSize: 12
    elide: Text.ElideRight
    Layout.maximumWidth: 220
  }
}
