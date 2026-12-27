import QtQuick
import QtQuick.Layouts

// 맵 비교 결과 한 줄: 색 + 한글 배지(추가/삭제/주소 이동/속성 변경/리셋 변경).
Rectangle {
  id: row
  property var entry: modelData
  width: ListView.view ? ListView.view.width : 0
  height: body.implicitHeight + 14; radius: 8; color: "#0AFFFFFF"

  function badgeColor(label) {
    if (label === "추가") { return "Theme.success" }
    if (label === "삭제") { return Theme.danger }
    if (label === "주소 이동") { return "#79C0FF" }
    if (label === "속성 변경") { return Theme.warn }
    if (label === "리셋 변경") { return "#D2A8FF" }
    return "#FFA657"
  }

  ColumnLayout {
    id: body
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.verticalCenter: parent.verticalCenter
    anchors.leftMargin: 8
    anchors.rightMargin: 8
    spacing: 2
    RowLayout {
      Layout.fillWidth: true
      spacing: 8
      Rectangle {
        radius: 6
        color: "#26FFFFFF"; border.width: 1
        border.color: row.entry ? row.badgeColor(row.entry.kindLabel)
                                : Theme.textDim
        implicitWidth: badgeLabel.implicitWidth + 14; implicitHeight: 22
        Text {
          id: badgeLabel
          anchors.centerIn: parent
          text: (row.entry ? row.entry.mark : "") + " "
                + (row.entry ? row.entry.kindLabel : "")
          color: row.entry ? row.badgeColor(row.entry.kindLabel)
                           : Theme.textDim
          font.pixelSize: 11
          font.bold: true
        }
      }
      Text {
        text: row.entry ? "[" + row.entry.scope + "] "
                        + row.entry.name : ""
        color: Theme.textMain
        font.pixelSize: 13
        font.bold: true
        elide: Text.ElideRight
        Layout.fillWidth: true
      }
      Rectangle {
        visible: row.entry ? row.entry.headerImpact === true : false
        radius: 6; color: "#33E03E63"
        implicitWidth: hdrText.implicitWidth + 14; implicitHeight: 22
        Text {
          id: hdrText
          anchors.centerIn: parent
          text: "C 헤더 영향 있음"
          color: Theme.accent
          font.pixelSize: 11
          font.bold: true
        }
      }
    }
    Text {
      text: (row.entry && row.entry.before.length > 0
             ? row.entry.before : "(없음)") + "  →  "
            + (row.entry && row.entry.after.length > 0
               ? row.entry.after : "(없음)")
      color: Theme.textBody
      font.pixelSize: 11
      font.family: Theme.mono
      elide: Text.ElideRight
      Layout.fillWidth: true
    }
    Text {
      text: row.entry ? row.entry.detail : ""
      color: Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideRight
      Layout.fillWidth: true
    }
  }
}
