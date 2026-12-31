import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 하단 로그/차단 사유 패널: 오류(원인·해결), 경고, 실행 로그. 내부 세로 스크롤.
Item {
  id: log
  property var ui: topBuilder.ui
  readonly property int errorCount: log.ui.errorCount || 0
  readonly property int warningCount: log.ui.warningCount || 0
  readonly property string pipeLog: log.ui.pipelineLog || ""

  ScrollView {
    id: scroll
    anchors.fill: parent
    contentWidth: availableWidth
    ScrollBar.vertical.policy: ScrollBar.AsNeeded
    ColumnLayout {
      width: scroll.availableWidth
      spacing: 4
      RowLayout {
        visible: log.errorCount > 0
        Layout.fillWidth: true
        spacing: 8
        StatusBadge { kind: "error"; label: "생성 차단" }
        Text {
          Layout.fillWidth: true
          text: "Top Verilog 생성이 차단되었습니다 — 오류 " + log.errorCount
                + "건 · 원인을 고친 뒤 [▶ 실행]"
          color: Theme.danger
          font.pixelSize: 12
          font.bold: true
          wrapMode: Text.Wrap
        }
      }
      Repeater {
        model: log.ui.errors || []
        delegate: ColumnLayout {
          Layout.fillWidth: true
          spacing: 1
          Text {
            Layout.fillWidth: true
            text: "• [" + (modelData.where || "") + "] "
                  + (modelData.cause || "")
            color: Theme.danger
            font.pixelSize: 11
            wrapMode: Text.Wrap
          }
          Text {
            Layout.fillWidth: true
            Layout.leftMargin: 12
            text: "→ " + (modelData.action || "")
            color: Theme.textBody
            font.pixelSize: 11
            wrapMode: Text.Wrap
          }
        }
      }
      Text {
        visible: log.warningCount > 0
        Layout.fillWidth: true
        text: "▲ 경고 " + log.warningCount + "건"
        color: Theme.warn
        font.pixelSize: 12
        font.bold: true
      }
      Repeater {
        model: log.ui.warnings || []
        delegate: Text {
          Layout.fillWidth: true
          text: "• " + (modelData.text || modelData.message || "")
          color: Theme.warn
          font.pixelSize: 11
          wrapMode: Text.Wrap
        }
      }
      Text {
        visible: log.pipeLog.length > 0
        Layout.fillWidth: true
        text: log.pipeLog
        color: Theme.textDim
        font.family: Theme.mono
        font.pixelSize: 11
        wrapMode: Text.Wrap
      }
      Text {
        visible: log.errorCount === 0 && log.warningCount === 0
                 && log.pipeLog.length === 0
        Layout.fillWidth: true
        text: (log.ui.statusText || "").length > 0
              ? log.ui.statusText
              : "실행하면 생성 로그와 차단 사유가 여기에 표시됩니다."
        color: Theme.textDim
        font.pixelSize: 11
        wrapMode: Text.Wrap
      }
    }
  }
}
