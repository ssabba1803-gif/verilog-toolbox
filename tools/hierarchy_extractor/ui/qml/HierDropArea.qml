import QtQuick

// RTL 폴더/.f/여러 파일을 창에 끌어다 놓으면 연다.
DropArea {
  anchors.fill: parent
  onDropped: function (drop) {
    if (!drop.hasUrls || drop.urls.length === 0) { return }
    if (drop.urls.length > 1) {
      hierExtractor.openFiles(drop.urls)
      return
    }
    var u = drop.urls[0].toString()
    if (u.toLowerCase().endsWith(".f")) {
      hierExtractor.openFilelist(u)
      return
    }
    hierExtractor.openFolder(u)
  }
}
