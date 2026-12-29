set(TOP_BACKEND_SOURCES
  "backend/TopAppController.h"
  "backend/TopAppController.cpp"
  "backend/TopControllerBuild.cpp"
  "backend/TopControllerApply.cpp"
  "backend/TopControllerState.cpp"
  "backend/TopControllerVars.cpp"
  "backend/TopControllerSave.cpp"
  "backend/TopControllerExports.cpp"
  "backend/TopControllerStubs.cpp"
  "backend/TopControllerRecent.cpp"
  "backend/TopControllerInstances.cpp"
  "backend/TopControllerInstancesSet.cpp"
  "backend/TopControllerInstanceIo.cpp"
  "backend/TopInstanceUtil.h"
  "backend/TopCheckUtil.h"
  "backend/TopCheckUtil.cpp"
  "backend/TopControllerCheck.cpp"
  "backend/TopControllerCheckUi.cpp"
  "backend/TopControllerExcelSave.cpp"
  "backend/TopExcelSaveUtil.h"
  "backend/TopExcelSaveUtil.cpp"
  "backend/TopExcelSaveInternal.h"
  "backend/TopExcelSaveRun.cpp"
  "backend/TopVerifyUtil.h"
  "backend/TopVerifyUtil.cpp"
  "backend/TopVerifyUi.cpp"
  "backend/TopControllerVerify.cpp"
  "backend/TopControllerVerifyExt.cpp"
  "backend/TopControllerDiagram.cpp"
  "backend/TopPipeline.h"
  "backend/TopPipelineInternal.h"
  "backend/TopPipeline.cpp"
  "backend/TopPipelineState.cpp"
  "backend/TopPipelineUi.cpp"
  "backend/TopPipelineTask.cpp"
  "backend/TopPipelineSteps.cpp"
  "backend/TopControllerPipeline.cpp"
)

add_library(top_backend STATIC ${TOP_BACKEND_SOURCES})
target_include_directories(top_backend PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(top_backend PUBLIC top_core top_verify toolbox_shared
                      Qt6::Core Qt6::Quick)

set(TOP_QML_FILES
  "qml/Theme.qml"
  "qml/Backdrop.qml"
  "qml/GlassPanel.qml"
  "qml/PillButton.qml"
  "qml/ToggleSwitch.qml"
  "qml/StatusBadge.qml"
  "qml/ModuleField.qml"
  "qml/TopHeader.qml"
  "qml/HeaderIconButton.qml"
  "qml/CanvasCopyButton.qml"
  "qml/DiagramPanel.qml"
  "qml/ConnectedModulesPanel.qml"
  "qml/ConnectedModuleRow.qml"
  "qml/VerifySummaryBar.qml"
  "qml/PipelineLog.qml"
  "qml/RunStopButton.qml"
  "qml/DropCard.qml"
  "qml/EmptyState.qml"
  "qml/FolderBar.qml"
  "qml/ModuleRow.qml"
  "qml/InstChip.qml"
  "qml/InstNameField.qml"
  "qml/InstToggles.qml"
  "qml/FileList.qml"
  "qml/ExportActions.qml"
  "qml/WarningPanel.qml"
  "qml/Workspace.qml"
  "qml/ErrorItem.qml"
  "qml/ErrorDialog.qml"
  "qml/AppDialogs.qml"
  "qml/RecentMenu.qml"
  "qml/TopBuilderPage.qml"
  "qml/ConnectionRow.qml"
  "qml/ConnectionEditFields.qml"
  "qml/ConnectionHeader.qml"
  "qml/ConnectionFilterRow.qml"
  "qml/ConnectionPanel.qml"
  "qml/VerilogPreviewTab.qml"
  "qml/EditSaveDialog.qml"
  "qml/VerifyBadge.qml"
  "qml/VerifyHeader.qml"
  "qml/VerifyFilterRow.qml"
  "qml/VerifyRow.qml"
  "qml/VerifyDetail.qml"
  "qml/VerifyPanel.qml"
)

set(UI_ICON_DIR "${CMAKE_SOURCE_DIR}/shared/icons/ui")
set(UI_ICON_NAMES
  "check" "check_green" "check_white" "close" "close_white"
  "code" "code_white" "compare" "copy" "copy_dark"
  "copy_white" "doc" "download" "download_white" "excel"
  "excel_green" "excel_white" "external" "file" "file_plus"
  "file_white" "folder" "folder_open" "folder_open_white" "image"
  "play" "play_white" "refresh" "refresh_white" "rotate"
  "save" "save_white" "search" "search_white" "slides"
  "stop_white" "swap" "undo"
)
set(UI_ICONS "")
foreach(icon_name IN LISTS UI_ICON_NAMES)
  list(APPEND UI_ICONS "${UI_ICON_DIR}/${icon_name}.svg")
  set_source_files_properties("${UI_ICON_DIR}/${icon_name}.svg"
    PROPERTIES QT_RESOURCE_ALIAS "icons/${icon_name}.svg")
endforeach()

foreach(qml_file IN LISTS TOP_QML_FILES)
  get_filename_component(qml_name "${qml_file}" NAME)
  set_source_files_properties("${qml_file}"
    PROPERTIES QT_RESOURCE_ALIAS "${qml_name}")
endforeach()
set_source_files_properties("qml/Theme.qml"
  PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

# 정적 QML 모듈(TopUi). ToolboxShell의 Loader가 qrc:/qt/qml/TopUi/ 경로로 읽는다.
qt_add_library(top_ui STATIC)
qt_add_qml_module(top_ui
  URI TopUi
  VERSION 1.0
  RESOURCE_PREFIX /qt/qml
  QML_FILES ${TOP_QML_FILES}
  RESOURCES ${UI_ICONS}
)
target_link_libraries(top_ui PUBLIC Qt6::Quick top_backend)
if(TARGET Qt6::QuickControls2)
  target_link_libraries(top_ui PUBLIC Qt6::QuickControls2)
endif()
if(TARGET Qt6::QuickDialogs2)
  target_link_libraries(top_ui PUBLIC Qt6::QuickDialogs2)
endif()
