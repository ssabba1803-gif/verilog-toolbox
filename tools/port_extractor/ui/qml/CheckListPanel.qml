import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 결과 하단 점검 목록: 프레임 없이 행만 보여 주고, 클릭 = 소스 팝업.
// 바깥 ScrollView 안에 들어가므로 자체 높이는 내용대로 늘어난다.
ColumnLayout {
  id: panel
  property var issues: []
  property string details: ""
  signal issueClicked(int sourceIndex)
  readonly property int rowH: 22
  spacing: 1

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
    Layout.leftMargin: 3
    Layout.topMargin: 2
    text: "점검 항목 없음"
    color: Theme.textDim
    font.pixelSize: 12
  }
  Repeater {
    model: panel.issues
    Rectangle {
      Layout.fillWidth: true
      Layout.preferredHeight: panel.rowH
      radius: 6
      color: itemArea.containsMouse ? "#14FFFFFF" : "transparent"
      RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 3; anchors.rightMargin: 10
        spacing: 8
        Image {
          width: 12; height: 12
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
  }
  Text {
    visible: panel.details.length > 0
    Layout.fillWidth: true
    Layout.topMargin: 2
    Layout.bottomMargin: 4
    text: panel.details
    color: Theme.warn
    font.pixelSize: 12
    wrapMode: Text.Wrap
  }
}
