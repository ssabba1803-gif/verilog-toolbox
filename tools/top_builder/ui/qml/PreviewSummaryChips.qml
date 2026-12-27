import QtQuick
import QtQuick.Layouts

// 저장 전 확인 탭의 요약 칩: 포트·wire·파라미터·인스턴스·경고·오류·미연결.
Flow {
  Layout.fillWidth: true
  spacing: 6
  Repeater {
    model: [
      { label: "포트 " + (topBuilder.ui.portCount || 0),
        color: Theme.accent },
      { label: "wire " + (topBuilder.ui.wireCount || 0),
        color: Theme.textBody },
      { label: "파라미터 " + (topBuilder.ui.paramCount || 0),
        color: Theme.textBody },
      { label: "인스턴스 " + (topBuilder.ui.instanceCount || 0),
        color: Theme.textBody },
      { label: "경고 " + (topBuilder.ui.warningCount || 0),
        color: Theme.warn },
      { label: "차단 오류 " + (topBuilder.ui.errorCount || 0),
        color: (topBuilder.ui.errorCount || 0) > 0 ? Theme.danger
                                                   : Theme.success },
      { label: "미연결 " + (topBuilder.ui.unconnectedCount || 0),
        color: (topBuilder.ui.unconnectedCount || 0) > 0 ? Theme.warn
                                                         : Theme.success }
    ]
    delegate: Rectangle {
      radius: 8
      implicitHeight: 24
      implicitWidth: chipText.implicitWidth + 18
      color: "#14FFFFFF"
      border.width: 1
      border.color: "#22FFFFFF"
      Text {
        id: chipText
        anchors.centerIn: parent
        text: modelData.label
        color: modelData.color
        font.pixelSize: 11
        font.bold: true
      }
    }
  }
}
