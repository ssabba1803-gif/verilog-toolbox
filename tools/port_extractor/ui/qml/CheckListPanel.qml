import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 결과 하단 오류·점검 목록: 최대 높이 제한 + 세로 스크롤, 클릭 = 소스 팝업.
GlassPanel {
  id: panel
  property var issues: []
  property string details: ""
  signal issueClicked(int sourceIndex)
  readonly property int rowH: 26
  readonly property int shownRows: Math.min(panel.issues.length, 4)
  readonly property bool hasDetails: panel.details.length > 0
  Layout.fillWidth: true
  Layout.preferredHeight: 34 + shownRows * rowH + (hasDetails ? 24 : 0)
  Layout.maximumHeight: 190
  strong: true

  function locOf(it) {
    if (!it) { return "" }
    var f = it.file || ""
    var ln = it.line || 0
    if (ln <= 0) { return f }
    var end = (it.endLine || 0) > ln ? "~" + it.endLine : ""
    return (f.length > 0 ? f + ":" : "") + ln + end
  }

  ColumnLayout {
    anchors.fill: parent
    anchors.leftMargin: 14; anchors.rightMargin: 10
    anchors.topMargin: 8; anchors.bottomMargin: 8
    spacing: 4

    RowLayout {
      Layout.fillWidth: true
      spacing: 7
      Image {
        width: 14; height: 14
        source: panel.issues.length > 0 ? "icons/status_warn.svg"
                                        : "icons/status_ok.svg"
        sourceSize.width: 28; sourceSize.height: 28
        smooth: true
        Layout.alignment: Qt.AlignVCenter
      }
      Text {
        text: "오류 · 점검 목록 (" + panel.issues.length + ")"
        color: Theme.textMain; font.pixelSize: 13; font.bold: true
      }
      Item { Layout.fillWidth: true; height: 1 }
      Text {
        text: panel.issues.length > 0
              ? "항목이 많으면 스크롤로 확인" : "점검할 항목이 없습니다"
        color: Theme.textDim; font.pixelSize: 11
      }
    }
    ListView {
      id: list
      Layout.fillWidth: true
      Layout.fillHeight: true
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
}
