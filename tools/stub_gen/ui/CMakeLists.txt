set(STUB_BACKEND_SOURCES
  "backend/StubAppController.h"
  "backend/StubAppController.cpp"
  "backend/StubControllerUi.cpp"
  "backend/StubControllerLoad.cpp"
  "backend/StubControllerEdit.cpp"
  "backend/StubControllerSave.cpp"
)

add_library(stub_backend STATIC ${STUB_BACKEND_SOURCES})
target_include_directories(stub_backend PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(stub_backend PUBLIC stub_core toolbox_shared Qt6::Core
                      Qt6::Quick)

set(STUB_QML_FILES
  "qml/Theme.qml"
  "qml/Backdrop.qml"
  "qml/GlassPanel.qml"
  "qml/PillButton.qml"
  "qml/HeaderIconButton.qml"
  "qml/StubDropdown.qml"
  "qml/StubHeader.qml"
  "qml/StubControls.qml"
  "qml/StubPortRow.qml"
  "qml/StubPortTable.qml"
  "qml/StubPreview.qml"
  "qml/StubEmptyCard.qml"
  "qml/StubAppDialogs.qml"
  "qml/StubToast.qml"
  "qml/StubGenPage.qml"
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

foreach(qml_file IN LISTS STUB_QML_FILES)
  get_filename_component(qml_name "${qml_file}" NAME)
  set_source_files_properties("${qml_file}"
    PROPERTIES QT_RESOURCE_ALIAS "${qml_name}")
endforeach()
set_source_files_properties("qml/Theme.qml"
  PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

# 정적 QML 모듈(StubUi). ToolboxShell의 Loader가 qrc:/qt/qml/StubUi/ 로 읽는다.
qt_add_library(stub_ui STATIC)
qt_add_qml_module(stub_ui
  URI StubUi
  VERSION 1.0
  RESOURCE_PREFIX /qt/qml
  QML_FILES ${STUB_QML_FILES}
  RESOURCES ${UI_ICONS}
)
target_link_libraries(stub_ui PUBLIC Qt6::Quick stub_backend)
if(TARGET Qt6::QuickControls2)
  target_link_libraries(stub_ui PUBLIC Qt6::QuickControls2)
endif()
if(TARGET Qt6::QuickDialogs2)
  target_link_libraries(stub_ui PUBLIC Qt6::QuickDialogs2)
endif()
