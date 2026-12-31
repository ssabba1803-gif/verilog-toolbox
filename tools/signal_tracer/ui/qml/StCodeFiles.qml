import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 불러온 소스 파일 목록(왼쪽): 검색 필터 + 클릭 시 해당 파일만 지연 로드.
Item {
  id: files
  property var list: []
  property string currentRel: ""
  property string filter: ""
  signal fileChosen(int index)

  function shown() {
    var out = []
    var f = filter.trim().toLowerCase()
    for (var i = 0; i < list.length; ++i) {
      if (f.length === 0 || list[i].toLowerCase().indexOf(f) >= 0) {
        out.push({ index: i, path: list[i] })
      }
    }
    return out
  }

  ColumnLayout {
    anchors.fill: parent
    spacing: 6
    Text {
      text: "불러온 파일 " + files.list.length + "개"
      color: Theme.textMain; font.pixelSize: 13; font.bold: true
    }
    TextField {
      id: filterBox
      Layout.fillWidth: true
      placeholderText: "파일 이름 검색"
      placeholderTextColor: "#8A8A93"
      text: files.filter; color: Theme.textMain; font.pixelSize: 12
      background: Rectangle {
        color: "#0AFFFFFF"; radius: 8; border.width: 1
        border.color: "#30FFFFFF"
      }
      onTextEdited: files.filter = filterBox.text
    }
    ListView {
      id: listView
      Layout.fillWidth: true
      Layout.fillHeight: true
      clip: true
      spacing: 2
      model: files.shown()
      ScrollBar.vertical: ScrollBar {
        policy: listView.contentHeight > listView.height
                ? ScrollBar.AlwaysOn : ScrollBar.AlwaysOff
      }
      delegate: Rectangle {
        property string filePath: modelData.path
        width: listView.width
        height: 30
        radius: 7
        color: modelData.path === files.currentRel ? "#338B5CF6"
             : (fileHover.hovered ? "#14FFFFFF" : "transparent")
        Text {
          anchors.left: parent.left; anchors.leftMargin: 8
          anchors.right: parent.right; anchors.rightMargin: 8
          anchors.verticalCenter: parent.verticalCenter
          text: modelData.path
          color: modelData.path === files.currentRel ? Theme.accent
               : Theme.textBody
          font.pixelSize: 11
          font.family: Theme.mono
          elide: Text.ElideMiddle
        }
        HoverHandler { id: fileHover }
        MouseArea {
          anchors.fill: parent; cursorShape: Qt.PointingHandCursor
          onClicked: files.fileChosen(modelData.index)
        }
      }
    }
    Text {
      visible: files.list.length === 0 || listView.count === 0
      Layout.fillWidth: true
      text: files.list.length === 0 ? "불러온 Verilog 파일이 없습니다"
                                    : "검색 결과 없음"
      color: Theme.textDim; font.pixelSize: 11
    }
  }
}
