set(BYPASS_BACKEND_SOURCES
  "backend/BypassAppController.h"
  "backend/BypassAppController.cpp"
  "backend/BypassControllerState.cpp"
  "backend/BypassControllerFiles.cpp"
  "backend/BypassControllerRecent.cpp"
  "backend/BypassControllerSave.cpp"
)

add_library(bypass_backend STATIC ${BYPASS_BACKEND_SOURCES})
target_include_directories(bypass_backend PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(bypass_backend PUBLIC bypass_core toolbox_shared
                      Qt6::Core Qt6::Quick)

set(BYPASS_QML_FILES
  "qml/Theme.qml"
  "qml/Backdrop.qml"
  "qml/GlassPanel.qml"
  "qml/PillButton.qml"
  "qml/ToggleSwitch.qml"
  "qml/StatusBadge.qml"
  "qml/RecentMenu.qml"
  "qml/AutoReloadBar.qml"
  "qml/BypassHeader.qml"
  "qml/BypassStepStrip.qml"
  "qml/BypassFileBar.qml"
  "qml/BypassPreview.qml"
  "qml/BypassEmptyCard.qml"
  "qml/BypassSummaryBar.qml"
  "qml/BypassErrorCard.qml"
  "qml/BypassAppDialogs.qml"
  "qml/BypassPage.qml"
)

foreach(qml_file IN LISTS BYPASS_QML_FILES)
  get_filename_component(qml_name "${qml_file}" NAME)
  set_source_files_properties("${qml_file}"
    PROPERTIES QT_RESOURCE_ALIAS "${qml_name}")
endforeach()
set_source_files_properties("qml/Theme.qml"
  PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

# 정적 QML 모듈(BypassUi). ToolboxShell의 Loader가 qrc:/qt/qml/BypassUi/로 읽는다.
qt_add_library(bypass_ui STATIC)
qt_add_qml_module(bypass_ui
  URI BypassUi
  VERSION 1.0
  RESOURCE_PREFIX /qt/qml
  QML_FILES ${BYPASS_QML_FILES}
)
target_link_libraries(bypass_ui PUBLIC Qt6::Quick bypass_backend)
if(TARGET Qt6::QuickControls2)
  target_link_libraries(bypass_ui PUBLIC Qt6::QuickControls2)
endif()
if(TARGET Qt6::QuickDialogs2)
  target_link_libraries(bypass_ui PUBLIC Qt6::QuickDialogs2)
endif()
