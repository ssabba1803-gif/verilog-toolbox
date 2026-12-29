set(APB_BACKEND_SOURCES
  "backend/ApbAppController.h"
  "backend/ApbAppController.cpp"
  "backend/AppControllerFiles.cpp"
  "backend/AppControllerSave.cpp"
  "backend/AppControllerRecent.cpp"
  "backend/AppControllerRun.cpp"
  "backend/AppControllerExports.cpp"
  "backend/AppControllerSpec.cpp"
  "backend/AppControllerSim.cpp"
  "backend/SimWorker.h"
  "backend/SimWorker.cpp"
  "backend/PreviewTableModel.h"
  "backend/PreviewTableModel.cpp"
  "backend/ErrorListModel.h"
  "backend/ErrorListModel.cpp"
  "backend/ApbDiffController.h"
  "backend/ApbDiffController.cpp"
  "backend/ApbDiffRun.cpp"
  "backend/ApbDiffCopy.cpp"
)

add_library(apb_backend STATIC ${APB_BACKEND_SOURCES})
target_include_directories(apb_backend PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(apb_backend PUBLIC apb_core toolbox_shared Qt6::Core
                      Qt6::Quick)

set(APB_QML_FILES
  "qml/Theme.qml"
  "qml/HeaderIconButton.qml"
  "qml/Backdrop.qml"
  "qml/GlassPanel.qml"
  "qml/PillButton.qml"
  "qml/StatusBadge.qml"
  "qml/DropCard.qml"
  "qml/ModuleField.qml"
  "qml/PreviewRow.qml"
  "qml/PreviewTable.qml"
  "qml/CodeView.qml"
  "qml/HeaderActions.qml"
  "qml/ToggleSwitch.qml"
  "qml/SimBar.qml"
  "qml/SimResultDialog.qml"
  "qml/PageOverlays.qml"
  "qml/ErrorItem.qml"
  "qml/ErrorDialog.qml"
  "qml/TopBar.qml"
  "qml/FileBar.qml"
  "qml/Workspace.qml"
  "qml/EmptyState.qml"
  "qml/AppDialogs.qml"
  "qml/RecentMenu.qml"
  "qml/AutoReloadBar.qml"
  "qml/MapDiffFiles.qml"
  "qml/MapDiffFileRow.qml"
  "qml/MapDiffRow.qml"
  "qml/MapDiffSummary.qml"
  "qml/MapDiffDialog.qml"
  "qml/ApbRegGeneratorPage.qml"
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
  "swap" "undo"
  "excel_open" "excel_template" "play_accent" "status_warn" "status_ok"

)
set(UI_ICONS "")
foreach(icon_name IN LISTS UI_ICON_NAMES)
  list(APPEND UI_ICONS "${UI_ICON_DIR}/${icon_name}.svg")
  set_source_files_properties("${UI_ICON_DIR}/${icon_name}.svg"
    PROPERTIES QT_RESOURCE_ALIAS "icons/${icon_name}.svg")
endforeach()

foreach(qml_file IN LISTS APB_QML_FILES)
  get_filename_component(qml_name "${qml_file}" NAME)
  set_source_files_properties("${qml_file}"
    PROPERTIES QT_RESOURCE_ALIAS "${qml_name}")
endforeach()
set_source_files_properties("qml/Theme.qml"
  PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

# 정적 QML 모듈(ApbUi). ToolboxShell의 Loader가 qrc:/qt/qml/ApbUi/ 경로로 읽는다.
qt_add_library(apb_ui STATIC)
qt_add_qml_module(apb_ui
  URI ApbUi
  VERSION 1.0
  RESOURCE_PREFIX /qt/qml
  QML_FILES ${APB_QML_FILES}
  RESOURCES ${UI_ICONS}
)
target_link_libraries(apb_ui PUBLIC Qt6::Quick apb_backend)
if(TARGET Qt6::QuickControls2)
  target_link_libraries(apb_ui PUBLIC Qt6::QuickControls2)
endif()
if(TARGET Qt6::QuickDialogs2)
  target_link_libraries(apb_ui PUBLIC Qt6::QuickDialogs2)
endif()
