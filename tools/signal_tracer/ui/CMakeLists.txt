set(ST_BACKEND_SOURCES
  "backend/StAppController.h"
  "backend/StControllerGraph.cpp"
  "backend/StControllerCache.cpp"
  "backend/StControllerLoad.cpp"
  "backend/StControllerOpen.cpp"
  "backend/StControllerTrace.cpp"
  "backend/StControllerState.cpp"
  "backend/StControllerExport.cpp"
  "backend/StControllerClip.cpp"
  "backend/StControllerCode.cpp"
  "backend/StControllerCodeMap.cpp"
)

add_library(st_backend STATIC ${ST_BACKEND_SOURCES})
target_include_directories(st_backend PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(st_backend PUBLIC st_core hier_backend hier_core
                      toolbox_shared Qt6::Core Qt6::Quick Qt6::Gui)
if(TARGET Qt6::Svg)
  target_compile_definitions(st_backend PRIVATE ST_HAS_SVG)
  target_link_libraries(st_backend PUBLIC Qt6::Svg)
endif()

set(ST_QML_FILES
  "qml/Theme.qml"
  "qml/HeaderIconButton.qml"
  "qml/Backdrop.qml"
  "qml/GlassPanel.qml"
  "qml/PillButton.qml"
  "qml/ToggleSwitch.qml"
  "qml/StCodeArea.qml"
  "qml/StHeader.qml"
  "qml/StEmptyCard.qml"
  "qml/StGraphInfo.qml"
  "qml/StQueryField.qml"
  "qml/StSearchBar.qml"
  "qml/StSuggestionChip.qml"
  "qml/StRow.qml"
  "qml/StHeadCell.qml"
  "qml/StTable.qml"
  "qml/StExportBar.qml"
  "qml/ZoomChip.qml"
  "qml/StPreviewView.qml"
  "qml/CanvasCopyButton.qml"
  "qml/StPreviewFooter.qml"
  "qml/StPreview.qml"
  "qml/StLoadPanel.qml"
  "qml/StLoadBar.qml"
  "qml/StPage.qml"
  "qml/StAppDialogs.qml"
  "qml/StCodePicker.qml"
  "qml/StCodeFiles.qml"
  "qml/StCodeToken.qml"
  "qml/StCodeView.qml"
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

foreach(qml_file IN LISTS ST_QML_FILES)
  get_filename_component(qml_name "${qml_file}" NAME)
  set_source_files_properties("${qml_file}"
    PROPERTIES QT_RESOURCE_ALIAS "${qml_name}")
endforeach()
set_source_files_properties("qml/Theme.qml"
  PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_library(st_ui STATIC)
qt_add_qml_module(st_ui
  URI StUi
  VERSION 1.0
  RESOURCE_PREFIX /qt/qml
  QML_FILES ${ST_QML_FILES}
  RESOURCES ${UI_ICONS}
)
target_link_libraries(st_ui PUBLIC Qt6::Quick st_backend)
if(TARGET Qt6::QuickControls2)
  target_link_libraries(st_ui PUBLIC Qt6::QuickControls2)
endif()
if(TARGET Qt6::QuickDialogs2)
  target_link_libraries(st_ui PUBLIC Qt6::QuickDialogs2)
endif()
