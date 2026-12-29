set(APB_DEMUX_BACKEND_SOURCES
  "backend/ApbDemuxAppController.h"
  "backend/ApbDemuxAppController.cpp"
  "backend/AdgControllerGenerate.cpp"
  "backend/AdgControllerState.cpp"
)
add_library(apb_demux_backend STATIC ${APB_DEMUX_BACKEND_SOURCES})
target_include_directories(apb_demux_backend PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(apb_demux_backend PUBLIC apb_demux_core toolbox_shared
                      Qt6::Core Qt6::Quick)

set(APB_DEMUX_QML_FILES
  "qml/Theme.qml"
  "qml/Backdrop.qml"
  "qml/HeaderIconButton.qml"
  "qml/CanvasCopyButton.qml"
  "qml/PillButton.qml"
  "qml/DemuxHeader.qml"
  "qml/DemuxChips.qml"
  "qml/DemuxRow.qml"
  "qml/DemuxTable.qml"
  "qml/DemuxDiagram.qml"
  "qml/DemuxChecks.qml"
  "qml/DemuxEmptyCard.qml"
  "qml/ApbDemuxPage.qml"
)

set(UI_ICON_DIR "${CMAKE_SOURCE_DIR}/shared/icons/ui")
set(UI_ICON_NAMES
  "check_green" "copy_dark" "excel_template" "excel_open"
  "play_accent" "refresh" "status_ok" "status_warn"
)
set(UI_ICONS "")
foreach(icon_name IN LISTS UI_ICON_NAMES)
  list(APPEND UI_ICONS "${UI_ICON_DIR}/${icon_name}.svg")
  set_source_files_properties("${UI_ICON_DIR}/${icon_name}.svg"
    PROPERTIES QT_RESOURCE_ALIAS "icons/${icon_name}.svg")
endforeach()

foreach(qml_file IN LISTS APB_DEMUX_QML_FILES)
  get_filename_component(qml_name "${qml_file}" NAME)
  set_source_files_properties("${qml_file}"
    PROPERTIES QT_RESOURCE_ALIAS "${qml_name}")
endforeach()
set_source_files_properties("qml/Theme.qml"
  PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

# 정적 QML 모듈(AdgUi). ToolboxShell의 Loader가 qrc:/qt/qml/AdgUi/로 읽는다.
qt_add_library(apb_demux_ui STATIC)
qt_add_qml_module(apb_demux_ui
  URI AdgUi
  VERSION 1.0
  RESOURCE_PREFIX /qt/qml
  QML_FILES ${APB_DEMUX_QML_FILES}
  RESOURCES ${UI_ICONS}
)
target_link_libraries(apb_demux_ui PUBLIC Qt6::Quick apb_demux_backend)
if(TARGET Qt6::QuickControls2)
  target_link_libraries(apb_demux_ui PUBLIC Qt6::QuickControls2)
endif()
if(TARGET Qt6::QuickDialogs2)
  target_link_libraries(apb_demux_ui PUBLIC Qt6::QuickDialogs2)
endif()
