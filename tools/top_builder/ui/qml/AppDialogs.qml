import QtQuick
import QtQuick.Dialogs

// 폴더 불러오기 대화상자.
Item {
  id: dialogs
  function openFolder() { folderDialog.open() }
  FolderDialog {
    id: folderDialog
    title: "su<숫자>_<모듈명>.xlsx 폴더 선택"
    onAccepted: topBuilder.openFolder(selectedFolder)
  }
}
