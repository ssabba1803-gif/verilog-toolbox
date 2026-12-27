set(MEM_BACKEND_SOURCES
  "backend/MemAppController.h"
  "backend/MemAppController.cpp"
  "backend/MemControllerState.cpp"
  "backend/MemControllerFiles.cpp"
  "backend/MemControllerSave.cpp"
  "backend/MemControllerConvert.cpp"
)

add_library(mem_backend STATIC ${MEM_BACKEND_SOURCES})
target_include_directories(mem_backend PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(mem_backend PUBLIC mem_core toolbox_shared
                      Qt6::Core Qt6::Quick)

set(MEM_QML_FILES
  "qml/Theme.qml"
  "qml/Backdrop.qml"
  "qml/GlassPanel.qml"
  "qml/PillButton.qml"
  "qml/ToggleSwitch.qml"
  "qml/RecentMenu.qml"
  "qml/AutoReloadBar.qml"
  "qml/MemHeader.qml"
  "qml/MemStepStrip.qml"
  "qml/MemFileBar.qml"
  "qml/MemSummaryChips.qml"
  "qml/MemSummaryCard.qml"
  "qml/MemCheckStrip.qml"
  "qml/MemErrorCard.qml"
  "qml/MemPreview.qml"
  "qml/MemCodeArea.qml"
  "qml/MemEmptyCard.qml"
  "qml/MemAppDialogs.qml"
  "qml/MemPage.qml"
)

foreach(qml_file IN LISTS MEM_QML_FILES)
  get_filename_component(qml_name "${qml_file}" NAME)
  set_source_files_properties("${qml_file}"
    PROPERTIES QT_RESOURCE_ALIAS "${qml_name}")
endforeach()
set_source_files_properties("qml/Theme.qml"
  PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

# 정적 QML 모듈(MemUi). ToolboxShell의 Loader가 qrc:/qt/qml/MemUi/로 읽는다.
qt_add_library(mem_ui STATIC)
qt_add_qml_module(mem_ui
  URI MemUi
  VERSION 1.0
  RESOURCE_PREFIX /qt/qml
  QML_FILES ${MEM_QML_FILES}
)
target_link_libraries(mem_ui PUBLIC Qt6::Quick mem_backend)
if(TARGET Qt6::QuickControls2)
  target_link_libraries(mem_ui PUBLIC Qt6::QuickControls2)
endif()
if(TARGET Qt6::QuickDialogs2)
  target_link_libraries(mem_ui PUBLIC Qt6::QuickDialogs2)
endif()
