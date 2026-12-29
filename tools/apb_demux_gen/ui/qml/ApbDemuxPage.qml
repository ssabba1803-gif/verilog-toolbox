import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts

Item {
  id: page
  property var ui: apbDemux.ui

  Backdrop { anchors.fill: parent }

  FileDialog {
    id: openDialog
    title: "APB 주소 맵 Excel(.xlsx) 열기"
    nameFilters: ["Excel 통합 문서 (*.xlsx)", "모든 파일 (*)"]
    onAccepted: apbDemux.openFile(selectedFile)
  }
  FileDialog {
    id: templateDialog
    title: "APB Demux Excel 템플릿 저장"
    fileMode: FileDialog.SaveFile
    nameFilters: ["Excel 통합 문서 (*.xlsx)"]
    defaultSuffix: "xlsx"
    selectedFile: page.ui.templateSuggestedUrl || ""
    onAccepted: apbDemux.saveTemplate(selectedFile)
  }
  FolderDialog {
    id: folderDialog
    title: "생성 파일 저장 폴더 (apb_demux_<SubTop>.v + "
           + "apb_demux_top.v + global_define.vh)"
    property bool thenSave: true
    onAccepted: {
      if (thenSave) { apbDemux.generate(selectedFolder) }
      else { apbDemux.setSaveDir(selectedFolder) }
    }
  }

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 10
    spacing: 6

    DemuxHeader {
      Layout.fillWidth: true
      Layout.rightMargin: 140
      ui: page.ui
      onTemplateRequested: templateDialog.open()
      onOpenRequested: openDialog.open()
      onRefreshRequested: apbDemux.refresh()
      onGenerateRequested: {
        if (apbDemux.generate("") === false) {
          folderDialog.thenSave = true
          folderDialog.currentFolder = page.ui.saveFolderUrl || ""
          folderDialog.open()
        }
      }
      onSavePathClicked: {
        folderDialog.thenSave = false
        folderDialog.currentFolder = page.ui.saveFolderUrl || ""
        folderDialog.open()
      }
    }
    DemuxEmptyCard {
      visible: page.ui.hasFile !== true
      Layout.fillWidth: true
      Layout.fillHeight: true
      statusText: page.ui.statusText || ""
      errorText: page.ui.errorText || ""
      onTemplateRequested: templateDialog.open()
      onOpenRequested: openDialog.open()
    }
    DemuxChips {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      chips: page.ui.chips || []
      active: page.ui.activeSubTop || ""
      onPicked: function (key) { apbDemux.selectChip(key) }
    }
    RowLayout {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      Layout.fillHeight: true
      spacing: 8
      DemuxTable {
        Layout.fillWidth: true
        Layout.fillHeight: true
        Layout.preferredWidth: 500
        rows: page.ui.rows || []
        onRowClicked: function (index) { apbDemux.toggleRow(index) }
      }
      DemuxDiagram {
        Layout.fillHeight: true
        Layout.preferredWidth: Math.round((page.width - 20) * 0.5)
        ui: page.ui
        onPptCopyRequested: apbDemux.copyDiagramSvg()
      }
    }
    DemuxChecks {
      visible: page.ui.hasFile === true
      Layout.fillWidth: true
      issues: page.ui.issues || []
      statusText: page.ui.statusText || ""
    }
  }

  DropArea {
    anchors.fill: parent
    onDropped: function (drop) {
      if (drop.hasUrls && drop.urls.length > 0) {
        apbDemux.openFile(drop.urls[0])
      }
    }
  }
}
