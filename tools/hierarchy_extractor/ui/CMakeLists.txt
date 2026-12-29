set(HIER_BACKEND_SOURCES
  "backend/HierAppController.h"
  "backend/HierControllerState.cpp"
  "backend/HierControllerUi.cpp"
  "backend/HierControllerLoad.cpp"
  "backend/HierControllerText.cpp"
  "backend/HierControllerOpen.cpp"
  "backend/HierControllerExtract.cpp"
  "backend/HierControllerSave.cpp"
  "backend/HierControllerTree.cpp"
  "backend/HierControllerTreeRows.cpp"
  "backend/LoadUiText.h"
  "backend/LoadUiText.cpp"
  "backend/LoadUi.h"
  "backend/LoadUi.cpp"
  "backend/LoadUiMap.cpp"
  "backend/HierLoader.h"
  "backend/HierLoader.cpp"
  "backend/HierWorker.h"
  "backend/HierWorker.cpp"
  "backend/HierLoadBridge.h"
  "backend/HierLoadBridge.cpp"
  "backend/HierTreeModel.h"
  "backend/HierTreeModel.cpp"
)

add_library(hier_backend STATIC ${HIER_BACKEND_SOURCES})
target_include_directories(hier_backend PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(hier_backend PUBLIC hier_core toolbox_shared
                      Qt6::Core Qt6::Quick)

set(HIER_QML_FILES
  "qml/Theme.qml"
  "qml/HeaderIconButton.qml"
  "qml/Backdrop.qml"
  "qml/GlassPanel.qml"
  "qml/PillButton.qml"
  "qml/ToggleSwitch.qml"
  "qml/RecentMenu.qml"
  "qml/HierCodeArea.qml"
  "qml/HierHeader.qml"
  "qml/HierEmptyCard.qml"
  "qml/HierSummaryBar.qml"
  "qml/HierOptionsBar.qml"
  "qml/HierTopPicker.qml"
  "qml/HierTopPopup.qml"
  "qml/HierTopRow.qml"
  "qml/HierPreviewTabs.qml"
  "qml/HierExportRow.qml"
  "qml/HierPreview.qml"
  "qml/HierTreeTab.qml"
  "qml/HierTreeRow.qml"
  "qml/HierAppDialogs.qml"
  "qml/HierLoadPanel.qml"
  "qml/HierLoadBar.qml"
  "qml/HierDropArea.qml"
  "qml/HierPage.qml"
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

foreach(qml_file IN LISTS HIER_QML_FILES)
  get_filename_component(qml_name "${qml_file}" NAME)
  set_source_files_properties("${qml_file}"
    PROPERTIES QT_RESOURCE_ALIAS "${qml_name}")
endforeach()
set_source_files_properties("qml/Theme.qml"
  PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

# 정적 QML 모듈(HierUi). ToolboxShell의 Loader가 qrc:/qt/qml/HierUi/로 읽는다.
qt_add_library(hier_ui STATIC)
qt_add_qml_module(hier_ui
  URI HierUi
  VERSION 1.0
  RESOURCE_PREFIX /qt/qml
  QML_FILES ${HIER_QML_FILES}
  RESOURCES ${UI_ICONS}
)
target_link_libraries(hier_ui PUBLIC Qt6::Quick hier_backend)
if(TARGET Qt6::QuickControls2)
  target_link_libraries(hier_ui PUBLIC Qt6::QuickControls2)
endif()
if(TARGET Qt6::QuickDialogs2)
  target_link_libraries(hier_ui PUBLIC Qt6::QuickDialogs2)
endif()
