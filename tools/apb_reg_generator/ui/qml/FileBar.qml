import QtQuick
import QtQuick.Layouts

// 연 파일 이름(강조) + 검증 상태 한 줄(프레임 없는 컴팩트 행).
Item {
  id: bar
  property string fileName: ""
  property string statusText: ""
  property bool validationOk: false

  implicitHeight: 22

  RowLayout {
    anchors.fill: parent
    anchors.leftMargin: 2
    spacing: 10
    Text {
      text: bar.fileName
      color: Theme.textMain
      font.pixelSize: 12
      font.bold: true
      elide: Text.ElideMiddle
      Layout.maximumWidth: 260
    }
    Text {
      text: bar.statusText
      color: bar.validationOk ? Theme.success : Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideRight
      Layout.fillWidth: true
    }
  }
}
