import QtQuick
import QtQuick.Layouts

// L1 연결 검증 헤더: 자동 검증 토글·다시 검증·요약 배지·보고서 저장.
ColumnLayout {
  id: head
  signal reportRequested()
  Layout.fillWidth: true
  spacing: 6
  RowLayout {
    Layout.fillWidth: true
    spacing: 8
    ToggleSwitch {
      checked: topBuilder.ui.verifyAfterBuild === true
      onToggled: function (v) { topBuilder.setVerifyAfterBuild(v) }
    }
    Text {
      text: "생성 후 검증"
      color: Theme.textBody
      font.pixelSize: 12
    }
    PillButton {
      text: "검증만 다시"
      iconSource: "icons/refresh.svg"
      tip: "L1 정적 왕복 검증 다시 실행"
      implicitHeight: 28
      enabled: topBuilder.ui.verifyAvailable === true
      onClicked: topBuilder.verifyNow()
    }
    Item { Layout.fillWidth: true }
    VerifyBadge {
      label: "PASS " + (topBuilder.ui.verifyPassBits || 0)
      tone: Theme.success
    }
    VerifyBadge {
      label: "실패 " + (topBuilder.ui.verifyFailCount || 0)
      tone: (topBuilder.ui.verifyFailCount || 0) > 0
             ? Theme.danger : Theme.textDim
    }
    VerifyBadge {
      label: "경고 " + (topBuilder.ui.verifyWarnCount || 0)
      tone: (topBuilder.ui.verifyWarnCount || 0) > 0
             ? Theme.warn : Theme.textDim
    }
  }
  RowLayout {
    Layout.fillWidth: true
    spacing: 8
    Text {
      Layout.fillWidth: true
      text: topBuilder.ui.verifySummary || ""
      color: (topBuilder.ui.verifyErrorText || "").length > 0
             ? Theme.danger : Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideRight
    }
    PillButton {
      text: "보고서 저장"
      iconSource: "icons/save.svg"
      tip: "검증 보고서(.txt/.csv) 저장"
      implicitHeight: 26
      enabled: topBuilder.ui.verifyRan === true
      onClicked: head.reportRequested()
    }
  }
}
