import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 자동 파이프라인 단계별 결과 칩 + 검증 로그(연결 검증 탭).
GlassPanel {
  id: card
  property var ui: topBuilder.ui
  readonly property var steps: card.ui.pipelineSteps || []
  readonly property string state: card.ui.pipelineState || "idle"

  implicitHeight: col.implicitHeight + 18

  function stateColor() {
    if (card.state === "running") { return Theme.accent }
    if (card.state === "cancelled") { return Theme.warn }
    if (card.state === "done") {
      return (card.ui.pipelineOverall || "") === "FAIL"
          ? Theme.danger : Theme.success
    }
    return Theme.textDim
  }
  function stepColor(status) {
    if (status === "PASS") { return Theme.success }
    if (status === "FAIL") { return Theme.danger }
    if (status === "SKIP") { return Theme.warn }
    if (status === "CANCELLED") { return Theme.danger }
    if (status === "RUNNING") { return Theme.accent }
    return Theme.textDim
  }

  ColumnLayout {
    id: col
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.verticalCenter: parent.verticalCenter
    anchors.margins: 10
    spacing: 4
    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Text {
        text: "파이프라인 로그"
        color: Theme.textMain
        font.pixelSize: 13
        font.bold: true
      }
      Text {
        text: card.ui.pipelineStateText || "대기"
        color: card.stateColor()
        font.pixelSize: 11
        font.bold: true
      }
      Item { Layout.fillWidth: true }
      Text {
        text: card.ui.pipelineProgressText || ""
        color: Theme.textDim
        font.pixelSize: 11
        elide: Text.ElideRight
      }
    }
    RowLayout {
      Layout.fillWidth: true
      spacing: 5
      Repeater {
        model: card.steps
        Rectangle {
          readonly property var st: modelData
          radius: 8
          implicitHeight: 20
          implicitWidth: chipText.implicitWidth + 14
          color: "#14FFFFFF"
          border.width: 1
          border.color: card.stepColor(st.status)
          Text {
            id: chipText
            anchors.centerIn: parent
            text: st.index + " " + st.label + " · " + st.status
            color: card.stepColor(st.status)
            font.pixelSize: 10
            font.bold: true
          }
        }
      }
      Item { Layout.fillWidth: true }
    }
    ScrollView {
      Layout.fillWidth: true
      Layout.preferredHeight: 132
      clip: true
      TextArea {
        id: logEdit
        objectName: "topPipelineLog"
        readOnly: true
        selectByMouse: true
        text: card.ui.pipelineLog || "▶ 실행을 누르면 단계별 결과가 여기에 남습니다."
        color: Theme.textBody
        selectionColor: Theme.accent
        selectedTextColor: Theme.accentDark
        font.family: Theme.mono
        font.pixelSize: 11
        wrapMode: TextEdit.WrapAnywhere
        background: Rectangle {
          color: "#0AFFFFFF"
          radius: 8
        }
      }
    }
  }
}
