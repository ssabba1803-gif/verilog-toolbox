import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 결과 하단 점검 목록: 프레임 없이 행만 최대한 보여 주고, 클릭 = 소스 팝업.
Item {
  id: panel
  property var issues: []
  property string details: ""
  signal issueClicked(int sourceIndex)
  readonly property int rowH: 24
  readonly property int maxRows: 10
  readonly property int shownRows: Math.min(panel.issues.length, panel.maxRows)
  readonly property bool hasDetails: panel.details.length > 0
  Layout.fillWidth: true
  Layout.preferredHeight: panel.issues.length === 0
      ? (panel.hasDetails ? 48 : 24)
      : panel.shownRows * panel.rowH + (panel.hasDetails ? 26 : 4)

  function locOf(it) {
    if (!it) { return "" }
    var f = it.file || ""
    var ln = it.line || 0
    if (ln <= 0) { return f }
    var end = (it.endLine || 0) > ln ? "~" + it.endLine : ""
    return (f.length > 0 ? f + ":" : "") + ln + end
  }

  Text {
    visible: panel.issues.length === 0
    anchors.left: parent.left
    anchors.leftMargin: 4
    anchors.top: parent.top
    anchors.topMargin: 3
    text: "점검 항목 없음"
    color: Theme.textDim
    font.pixelSize: 12
  }
  Text {
    visible: panel.issues.length === 0 && panel.hasDetails
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.bottom: parent.bottom
    text: panel.details
    color: Theme.warn
    font.pixelSize: 12
    wrapMode: Text.Wrap
  }
  ListView {
    id: list
    visible: panel.issues.length > 0
    anchors.fill: parent
    clip: true
    spacing: 2
    boundsBehavior: Flickable.StopAtBounds
    model: panel.issues
    ScrollBar.vertical: ScrollBar {
      policy: ScrollBar.AsNeeded
      width: 9
      contentItem: Rectangle { implicitWidth: 6; radius: 3
        color: Theme.borderTop }
      background: Rectangle { implicitWidth: 9; color: "transparent" }
    }
    delegate: Rectangle {
      width: list.width
      height: panel.rowH
      radius: 6
      color: itemArea.containsMouse ? "#14FFFFFF" : "transparent"
      RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 4; anchors.rightMargin: 12
        spacing: 8
        Image {
          width: 13; height: 13
          source: "icons/status_warn.svg"
          sourceSize.width: 26; sourceSize.height: 26
          smooth: true
          Layout.alignment: Qt.AlignVCenter
        }
        Text {
          text: modelData.name || ""
          color: Theme.accent; font.pixelSize: 12; font.bold: true
          Layout.preferredWidth: 92; elide: Text.ElideRight
        }
        Text {
          text: panel.locOf(modelData)
          color: Theme.textDim; font.pixelSize: 12
          Layout.preferredWidth: 132; elide: Text.ElideRight
        }
        Text {
          text: modelData.note || ""
          color: Theme.textBody; font.pixelSize: 12
          Layout.fillWidth: true; elide: Text.ElideRight
        }
      }
      MouseArea {
        id: itemArea
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: panel.issueClicked(modelData.index)
      }
      ToolTip.visible: itemArea.containsMouse &&
                         (modelData.note || "").length > 0
      ToolTip.delay: 350
      ToolTip.text: modelData.note || ""
    }
    footer: Text {
      visible: panel.hasDetails
      width: list.width
      bottomPadding: 4
      text: panel.details
      color: Theme.warn
      font.pixelSize: 12
      wrapMode: Text.Wrap
    }
  }
}
