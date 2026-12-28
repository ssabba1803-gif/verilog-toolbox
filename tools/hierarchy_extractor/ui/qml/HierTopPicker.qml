import QtQuick
import QtQuick.Window

// Top 후보 선택기 버튼. 정렬·필터·팝업은 HierTopPopup이 맡는다.
// 후보가 50~500개여도 높이 제한 스크롤 + 검색 팝업이라 안전하다.
Item {
  id: picker
  objectName: "topPicker"
  property var candidates: []       // [{name, instances}] (정렬된 순서)
  property string current: ""
  property bool filterNoise: true   // tb_* / *_tb / 단독(하위 0) 숨기기
  property string query: ""
  readonly property bool popupOpen: popup.opened
  signal picked(string name)

  readonly property var filtered: !filterNoise ? candidates
      : candidates.filter(function (c) { return !isNoise(c) })
  // 필터 적용 후 0개가 되면 자동으로 필터를 무시해 빈 목록을 막는다.
  readonly property var shown: filtered.length > 0 ? filtered : candidates
  readonly property var visibleList: (query || "").length === 0 ? shown
      : shown.filter(function (c) {
          var n = ((c && c.name) || "").toLowerCase()
          return n.indexOf(query.toLowerCase()) >= 0
        })
  readonly property var currentItem: (function () {
    for (var i = 0; i < shown.length; ++i) {
      if (shown[i].name === current) { return shown[i] }
    }
    return shown.length > 0 ? shown[0] : null
  })()

  implicitWidth: 250
  implicitHeight: 32

  function isNoise(c) {
    var n = ((c && c.name) || "").toLowerCase()
    if (((c && c.instances) || 0) <= 0 || n.indexOf("tb_") === 0) {
      return true
    }
    return n.length > 3 && n.indexOf("_tb") === n.length - 3
  }
  function openPopup() {
    query = ""
    var bottom = picker.mapToItem(null, 0, picker.height).y
    popup.flipUp = bottom + 360 > Window.height
    popup.open()
  }
  function closePopup() { popup.close() }
  function pick(index) {
    if (index < 0 || index >= visibleList.length) { return }
    picked(visibleList[index].name)
    popup.close()
  }

  Rectangle {
    anchors.fill: parent
    radius: 8
    color: "#0AFFFFFF"
    border.width: 1
    border.color: "#30FFFFFF"
    Text {
      anchors.left: parent.left
      anchors.leftMargin: 10
      anchors.right: arrow.left
      anchors.rightMargin: 6
      anchors.verticalCenter: parent.verticalCenter
      text: picker.currentItem
            ? picker.currentItem.name + " (하위 "
              + picker.currentItem.instances + ")" : "Top 선택"
      color: Theme.textMain
      font.pixelSize: 12
      elide: Text.ElideRight
    }
    Text {
      id: arrow
      anchors.right: parent.right
      anchors.rightMargin: 10
      anchors.verticalCenter: parent.verticalCenter
      text: "▾"
      color: Theme.accent
      font.pixelSize: 12
    }
    MouseArea {
      anchors.fill: parent
      cursorShape: Qt.PointingHandCursor
      onClicked: picker.openPopup()
    }
  }
  HierTopPopup { id: popup; picker: picker }
}
