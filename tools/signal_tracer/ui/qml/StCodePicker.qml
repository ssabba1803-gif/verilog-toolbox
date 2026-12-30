import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// [코드에서 선택] 패널: 왼쪽 파일 목록 + 오른쪽 원문(신호 클릭 → 즉시 추적).
// 경계 손잡이로 창 크기를, 가운데 핸들로 파일 목록 폭을 조절한다.
GlassPanel {
  id: picker
  objectName: "stCodePicker"
  property var view: ({})
  signal closeRequested()
  signal resized(real newWidth, real newHeight)

  strong: true
  solid: true

  SplitView {
    anchors.fill: parent
    anchors.margins: 12
    orientation: Qt.Horizontal
    handle: Rectangle {
      implicitWidth: 8
      radius: 4
      color: SplitHandle.pressed ? Theme.accentPressed
           : (SplitHandle.hovered ? Theme.accent : "#2F3346")
      Rectangle {
        anchors.centerIn: parent
        width: 3
        height: 44
        radius: 1.5
        color: SplitHandle.pressed || SplitHandle.hovered
               ? Theme.accentDark : "#6B7280"
      }
    }
    StCodeFiles {
      SplitView.preferredWidth: 260
      SplitView.minimumWidth: 150
      SplitView.fillHeight: true
      list: signalTracer.codeFiles || []
      currentRel: picker.view.relPath || ""
      onFileChosen: function (idx) { signalTracer.pickCodeFile(idx) }
    }
    ColumnLayout {
      SplitView.fillWidth: true
      SplitView.minimumWidth: 320
      SplitView.fillHeight: true
      spacing: 6
      RowLayout {
        Layout.fillWidth: true
        spacing: 8
        Text {
          Layout.fillWidth: true
          text: picker.view.relPath || "파일을 선택하세요"
          color: Theme.textMain
          font.pixelSize: 12
          font.bold: true
          font.family: Theme.mono
          elide: Text.ElideMiddle
        }
        Text {
          visible: (picker.view.relPath || "").length > 0
          text: picker.view.totalLines + "줄"
                + (picker.view.truncated === true
                   ? " (앞 " + picker.view.shownLines + "줄)" : "")
                + " · 신호 " + (picker.view.signalTokens || 0) + "토큰"
                + " · " + Number(picker.view.elapsedMs || 0).toFixed(2) + "ms"
                + (picker.view.cached === true ? " · 캐시" : "")
                + (picker.view.fileTruncated === true ? " · 일부만" : "")
          color: picker.view.cached === true ? Theme.success : Theme.textDim
          font.pixelSize: 10
        }
        PillButton {
          text: "닫기"
          implicitHeight: 26
          onClicked: picker.closeRequested()
        }
      }
      Text {
        visible: (picker.view.relPath || "").length === 0
        Layout.fillWidth: true
        Layout.fillHeight: true
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        text: "왼쪽에서 파일을 고르면 원문이 보입니다. "
              + "강조된 신호를 클릭하면 바로 추적합니다."
        color: Theme.textDim
        font.pixelSize: 12
        wrapMode: Text.WordWrap
      }
      StCodeView {
        visible: (picker.view.relPath || "").length > 0
        Layout.fillWidth: true
        Layout.fillHeight: true
        lines: picker.view.lines || []
      }
    }
  }

  StResizeHandles {
    anchors.fill: parent
    target: picker
    onResized: function (w, h) { picker.resized(w, h) }
  }
}
