import QtQuick
import QtQuick.Layouts

// 요약표 한 행: 구분 · 인스턴스/계층 · 포트명(슬라이스) · 파일:줄 · 비고.
Rectangle {
  id: row
  property var rowData: ({})
  property bool alt: false

  height: 22
  radius: 5
  color: row.alt ? "#0AFFFFFF" : "transparent"

  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 4
    spacing: 8
    Text {
      text: row.rowData.role || ""
      color: row.rowData.role === "DRIVER" ? Theme.accent
             : (row.rowData.role === "LOAD" ? Theme.success
                : Theme.textBody)
      font.pixelSize: 11
      font.bold: true
      Layout.preferredWidth: 64
    }
    Text {
      text: row.rowData.instance || ""
      color: Theme.textMain
      font.pixelSize: 11
      font.family: Theme.mono
      elide: Text.ElideMiddle
      Layout.fillWidth: true
    }
    Text {
      text: row.rowData.port || ""
      color: Theme.textMain
      font.pixelSize: 11
      font.family: Theme.mono
      elide: Text.ElideRight
      Layout.preferredWidth: 170
    }
    Text {
      text: row.rowData.fileLine || ""
      color: Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideMiddle
      Layout.preferredWidth: 140
    }
    Text {
      text: row.rowData.note || ""
      color: Theme.textBody
      font.pixelSize: 11
      Layout.preferredWidth: 100
    }
  }
}
