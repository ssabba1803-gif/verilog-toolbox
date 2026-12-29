set(VPE_BACKEND_SOURCES
  "backend/VpeAppController.h"
  "backend/VpeAppController.cpp"
  "backend/VpeTopLinkUi.h"
  "backend/VpeTopLinkUi.cpp"
  "backend/AppControllerTop.cpp"
  "backend/AppControllerTopSwitch.cpp"
  "backend/AppControllerSteps.cpp"
  "backend/AppControllerRun.cpp"
  "backend/AppControllerFlow.cpp"
  "backend/AppControllerFlowPath.cpp"
  "backend/AppControllerResult.cpp"
  "backend/AppControllerFlowInfo.cpp"
  "backend/AppControllerDiag.cpp"
  "backend/AppControllerExport.cpp"
  "backend/AppControllerOptions.cpp"
  "backend/AppControllerRecent.cpp"
  "backend/AppControllerSaveDir.cpp"
  "backend/PreviewModel.h"
  "backend/PreviewModel.cpp"
  "backend/PreviewModelData.cpp"
  "backend/PreviewModelFilter.cpp"
  "backend/PortCheckLabel.h"
  "backend/PortCheckLabel.cpp"
  "backend/AppControllerSource.cpp"
  "backend/SourceSnippet.h"
  "backend/SourceSnippet.cpp"
  "backend/SettingsStore.h"
  "backend/SettingsStore.cpp"
  "backend/ClipboardCopier.h"
  "backend/ClipboardCopier.cpp"
  "backend/VpeBlockPreview.h"
  "backend/VpeBlockPreview.cpp"
  "backend/VpeBlockPreviewOut.cpp"
  "backend/AppControllerBlock.cpp"
  "backend/VpeFolderPreview.h"
  "backend/VpeFolderPreview.cpp"
  "backend/VpeFolderPreviewPick.cpp"
  "backend/VpeFolderPreviewUi.cpp"
  "backend/ConfigText.h"
  "backend/ConfigText.cpp"
  "backend/Worker.h"
  "backend/Worker.cpp"
  "backend/BatchWorker.h"
  "backend/BatchWorker.cpp"
  "backend/VpeFolderController.h"
  "backend/VpeFolderController.cpp"
  "backend/VpeFolderScan.cpp"
  "backend/VpeFolderUi.cpp"
  "backend/VpeFolderDiag.cpp"
  "backend/VpeFolderWarn.cpp"
  "backend/VpeFolderBatch.cpp"
  "backend/VpeFolderBatchDone.cpp"
  "backend/VpeFolderTop.cpp"
)

add_library(vpe_backend STATIC ${VPE_BACKEND_SOURCES})
target_include_directories(vpe_backend PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(vpe_backend PUBLIC vpe_core toolbox_shared Qt6::Core
                      Qt6::Quick)

set(VPE_QML_FILES
  "qml/Theme.qml"
  "qml/Backdrop.qml"
  "qml/GlassPanel.qml"
  "qml/PillButton.qml"
  "qml/IconButton.qml"
  "qml/ToggleSwitch.qml"
  "qml/SearchField.qml"
  "qml/StatusBadge.qml"
  "qml/DropCard.qml"
  "qml/FolderRow.qml"
  "qml/FolderHeader.qml"
  "qml/FolderOutputBar.qml"
  "qml/FolderBatchStatus.qml"
  "qml/FolderScreen.qml"
  "qml/StepList.qml"
  "qml/ProgressScreen.qml"
  "qml/PortRow.qml"
  "qml/PortRowCells.qml"
  "qml/PortHeaderRow.qml"
  "qml/PortListView.qml"
  "qml/PortTable.qml"
  "qml/PortFilters.qml"
  "qml/FilterChip.qml"
  "qml/ConcatDetail.qml"
  "qml/CheckListPanel.qml"
  "qml/SourceSnippetPopup.qml"
  "qml/SourceCodeView.qml"
  "qml/CanvasFitButton.qml"
  "qml/ResultActions.qml"
  "qml/SaveFolderBar.qml"
  "qml/ResultScreen.qml"
  "qml/TextAreaBox.qml"
  "qml/SettingsAdvanced.qml"
  "qml/SettingsDialog.qml"
  "qml/ModuleChoiceDialog.qml"
  "qml/AutoReloadBar.qml"
  "qml/TopInstancePicker.qml"
  "qml/FolderTopPicker.qml"
  "qml/TopLinkBar.qml"
  "qml/VpeHeader.qml"
  "qml/PortExtractorPage.qml"
  "qml/BlockView.qml"
  "qml/VpeZoomChip.qml"
  "qml/BlockPortTable.qml"
  "qml/BlockTabChip.qml"
  "qml/CanvasCopyButton.qml"
  "qml/BlockDiagramPanel.qml"
)

set(UI_ICON_DIR "${CMAKE_SOURCE_DIR}/shared/icons/ui")
set(UI_ICON_NAMES
  "check" "check_green" "check_white" "close" "close_white"
  "code" "code_white" "compare" "copy" "copy_dark"
  "copy_white" "doc" "download" "download_white" "excel"
  "excel_green" "excel_white" "external" "file" "file_plus"
  "file_white" "fit" "folder" "folder_open" "folder_open_white" "image"
  "play" "play_white" "refresh" "refresh_white" "rotate"
  "save" "save_white" "search" "search_white" "slides"
  "status_ok" "status_warn"
  "swap" "undo"
)
set(UI_ICONS "")
foreach(icon_name IN LISTS UI_ICON_NAMES)
  list(APPEND UI_ICONS "${UI_ICON_DIR}/${icon_name}.svg")
  set_source_files_properties("${UI_ICON_DIR}/${icon_name}.svg"
    PROPERTIES QT_RESOURCE_ALIAS "icons/${icon_name}.svg")
endforeach()

foreach(qml_file IN LISTS VPE_QML_FILES)
  get_filename_component(qml_name "${qml_file}" NAME)
  set_source_files_properties("${qml_file}"
    PROPERTIES QT_RESOURCE_ALIAS "${qml_name}")
endforeach()
set_source_files_properties("qml/Theme.qml"
  PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

# 정적 QML 모듈(VpeUi). ToolboxShell의 Loader가 qrc:/qt/qml/VpeUi/ 경로로 읽는다.
qt_add_library(vpe_ui STATIC)
qt_add_qml_module(vpe_ui
  URI VpeUi
  VERSION 1.0
  RESOURCE_PREFIX /qt/qml
  QML_FILES ${VPE_QML_FILES}
  RESOURCES ${UI_ICONS}
)
target_link_libraries(vpe_ui PUBLIC Qt6::Quick vpe_backend)
if(TARGET Qt6::QuickControls2)
  target_link_libraries(vpe_ui PUBLIC Qt6::QuickControls2)
endif()
if(TARGET Qt6::QuickDialogs2)
  target_link_libraries(vpe_ui PUBLIC Qt6::QuickDialogs2)
endif()
