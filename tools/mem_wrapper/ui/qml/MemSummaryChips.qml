import QtQuick
import QtQuick.Layouts

// ② 요약 카드의 윗줄: 제목 + 종류·크기·IP·모드·초기값 칩.
RowLayout {
  id: chips
  property var ui: ({})
  readonly property string type: ui.memoryType || ""

  Layout.fillWidth: true
  spacing: 8
    Text {
      text: "② 메모리 요약"
      color: Theme.textMain
      font.pixelSize: 13
      font.bold: true
    }
    Repeater {
      model: [
        { label: chips.type, color: Theme.accent },
        { label: "Depth " + (chips.ui.depth || 0) + " × Width "
                 + (chips.ui.width || 0), color: Theme.textBody },
        { label: "Addr " + (chips.ui.addrWidth || 0) + "bit",
          color: Theme.textBody },
        { label: "IP " + (chips.ui.ipModule || ""), color: Theme.memFpga },
        { label: "Mode " + (chips.ui.mode || ""), color: Theme.textBody },
        { label: chips.ui.hasInit === true
                 ? "초기값 " + chips.ui.initCount + "개 (.hex/.coe)"
                 : "초기값 없음",
          color: chips.ui.hasInit === true ? Theme.memInit
                                          : Theme.textDim }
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
    Item { Layout.fillWidth: true }
    Text {
      visible: chips.ui.hasInit === true
      text: (chips.ui.outputName || "") + " · " + (chips.ui.tclName || "")
      color: Theme.textDim
      font.family: Theme.mono
      font.pixelSize: 11
    }
  }
