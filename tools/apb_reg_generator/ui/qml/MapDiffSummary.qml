import QtQuick
import QtQuick.Layouts

// 비교 요약 + C 헤더(SW) 영향 요약 상자.
GlassPanel {
  id: sum
  property var ui: ({})

  implicitHeight: textCol.implicitHeight + 24
  visible: sum.ui.hasResult === true

  ColumnLayout {
    id: textCol
    anchors.fill: parent
    anchors.margins: 12
    spacing: 4
    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Text {
        text: sum.ui.summaryText || ""
        color: Theme.textMain
        font.pixelSize: 13
        font.bold: true
        wrapMode: Text.WordWrap
        Layout.fillWidth: true
      }
      Rectangle {
        radius: 6
        color: sum.ui.headerImpact === true ? "#33FFD24A" : "#22FFFFFF"
        implicitWidth: impactText.implicitWidth + 14
        implicitHeight: 22
        Text {
          id: impactText
          anchors.centerIn: parent
          text: sum.ui.headerImpact === true
                ? "C 헤더 영향 있음" : "C 헤더 영향 없음"
          color: sum.ui.headerImpact === true ? Theme.warn : Theme.textDim
          font.pixelSize: 11
          font.bold: true
        }
      }
    }
    Text {
      text: ((sum.ui.headerLines || []).join("\n"))
      color: Theme.textBody
      font.pixelSize: 11
      font.family: Theme.mono
      wrapMode: Text.WrapAnywhere
      Layout.fillWidth: true
      maximumLineCount: 4
      elide: Text.ElideRight
    }
  }
}
