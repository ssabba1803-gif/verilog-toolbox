import QtQuick
import QtQuick.Layouts

// 상단 한 줄: TB Gen · *.v / *.xlsx → tb_*.v · 열기 아이콘 2종 ·
// 최근 파일 · 연 파일 경로(버튼 바로 옆, 가운데 생략).
RowLayout {
  id: bar
  property var recentFiles: []
  property string pathText: ""
  signal openVerilogRequested()
  signal openExcelRequested()
  signal recentChosen(string path)

  z: 50
  spacing: 6

  Text {
    text: "TB Gen"
    color: Theme.textMain
    font.pixelSize: 18
    font.bold: true
  }
  Text {
    text: "*.v / *.xlsx → tb_*.v"
    color: Theme.textDim
    font.pixelSize: 11
    Layout.alignment: Qt.AlignBottom
    Layout.bottomMargin: 2
    Layout.rightMargin: 4
  }
  HeaderIconButton {
    objectName: "tbOpenVerilogButton"
    iconSource: "icons/file.svg"
    tip: "Verilog(.v/.sv) 파일 열기"
    onClicked: bar.openVerilogRequested()
  }
  HeaderIconButton {
    objectName: "tbOpenExcelButton"
    iconSource: "icons/excel_open.svg"
    tip: "Port Ext 5열 Excel(.xlsx) 열기"
    onClicked: bar.openExcelRequested()
  }
  Rectangle {
    width: 1
    height: 18
    color: Theme.borderMid
    Layout.leftMargin: 2
    Layout.rightMargin: 2
  }
  RecentMenu {
    entries: bar.recentFiles
    onChosen: function (path) { bar.recentChosen(path) }
  }
  // 열어 둔 파일 경로는 오른쪽 끝이 아니라 열기 버튼들 바로 옆에 둔다.
  Item {
    objectName: "tbPathText"
    Layout.fillWidth: true
    Layout.minimumWidth: 40
    Layout.leftMargin: 4
    Layout.preferredHeight: 24
    Text {
      anchors.fill: parent
      horizontalAlignment: Text.AlignLeft
      verticalAlignment: Text.AlignVCenter
      text: bar.pathText
      color: Theme.textDim
      font.pixelSize: 11
      elide: Text.ElideMiddle
    }
  }
}
