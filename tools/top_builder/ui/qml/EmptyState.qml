import QtQuick

Item {
  id: state
  property string statusText: ""
  property string errorText: ""
  signal folderChosen(string path)
  signal folderRequested()

  DropCard {
    anchors.centerIn: parent
    width: Math.min(parent.width - 40, 780)
    height: Math.min(parent.height - 30, 460)
    statusText: state.statusText
    errorText: state.errorText
    onFolderChosen: function (path) { state.folderChosen(path) }
    onFolderRequested: state.folderRequested()
  }
}
