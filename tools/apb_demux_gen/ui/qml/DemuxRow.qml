import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 표 한 행: 상태 ✓/△! · SubTop · Algorithm · BASE · END · Define · 사유.
Rectangle {
  id: row
  property var rowData: ({})
  signal clicked()

  height: 31
  radius: 8
  color: row.rowData.selected === true ? "#241C3A"
      : (area.containsMouse ? "#1F2130" : "transparent")
  border.width: row.rowData.selected === true ? 1 : 0
  border.color: Theme.accentStrong

  MouseArea {
    id: area
    anchors.fill: parent
    hoverEnabled: true
    cursorShape: Qt.PointingHandCursor
    onClicked: row.clicked()
  }

  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 8
    anchors.rightMargin: 8
    spacing: 0

    Item {
      Layout.preferredWidth: 34
      Layout.preferredHeight: 18
      Image {
        anchors.verticalCenter: parent.verticalCenter
        width: 16
        height: 16
        source: row.rowData.ok === true ? "icons/status_ok.svg"
                                     : "icons/status_warn.svg"
        sourceSize.width: 32
        sourceSize.height: 32
        fillMode: Image.PreserveAspectFit
      }
    }
    Text {
      Layout.preferredWidth: 52
      text: row.rowData.subTop || ""
      color: Theme.textMain
      font.pixelSize: 12
      elide: Text.ElideRight
    }
    Text {
      Layout.preferredWidth: 78
      text: row.rowData.algorithm || ""
      color: Theme.textMain
      font.pixelSize: 12
      elide: Text.ElideRight
    }
    Text {
      Layout.preferredWidth: 62
      text: row.rowData.base || ""
      color: "#7AA2F7"
      font.pixelSize: 12
      elide: Text.ElideRight
    }
    Text {
      Layout.preferredWidth: 62
      text: row.rowData.end || ""
      color: "#7AA2F7"
      font.pixelSize: 12
      elide: Text.ElideRight
    }
    Text {
      Layout.fillWidth: true
      Layout.minimumWidth: 90
      text: row.rowData.defineText || ""
      color: Theme.textBody
      font.pixelSize: 11
      elide: Text.ElideRight
    }
    Text {
      visible: row.width > 470
      Layout.preferredWidth: 72
      horizontalAlignment: Text.AlignLeft
      text: row.rowData.note || ""
      color: "#F59E0B"
      font.pixelSize: 10
      elide: Text.ElideRight
    }
  }
}
