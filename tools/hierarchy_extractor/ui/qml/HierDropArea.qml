import QtQuick

// RTL 폴더를 창에 끌어다 놓으면 연다.
DropArea {
  anchors.fill: parent
  onDropped: function (drop) {
    if (!drop.hasUrls || drop.urls.length === 0) { return }
    hierExtractor.openFolder(drop.urls[0].toString())
  }
}
