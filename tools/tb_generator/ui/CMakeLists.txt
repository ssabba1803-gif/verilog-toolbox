set(TB_BACKEND_SOURCES
  "backend/TbAppController.h"
  "backend/TbAppController.cpp"
  "backend/TbControllerFiles.cpp"
  "backend/TbControllerRecent.cpp"
  "backend/TbControllerEdit.cpp"
  "backend/TbControllerSave.cpp"
)

add_library(tb_backend STATIC ${TB_BACKEND_SOURCES})
target_include_directories(tb_backend PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(tb_backend PUBLIC tb_core toolbox_shared Qt6::Core
                      Qt6::Quick)

set(TB_QML_FILES
  "qml/Theme.qml"
  "qml/Backdrop.qml"
  "qml/GlassPanel.qml"
  "qml/PillButton.qml"
  "qml/ToggleSwitch.qml"
  "qml/MonoField.qml"
  "qml/StatusBadge.qml"
  "qml/RecentMenu.qml"
  "qml/AutoReloadBar.qml"
  "qml/TbHeader.qml"
  "qml/StepStrip.qml"
  "qml/ClockResetPanel.qml"
  "qml/TbFileBar.qml"
  "qml/TbEmptyCard.qml"
  "qml/TbPreview.qml"
  "qml/TbAppDialogs.qml"
  "qml/TbGeneratorPage.qml"
)

foreach(qml_file IN LISTS TB_QML_FILES)
  get_filename_component(qml_name "${qml_file}" NAME)
  set_source_files_properties("${qml_file}"
    PROPERTIES QT_RESOURCE_ALIAS "${qml_name}")
endforeach()
set_source_files_properties("qml/Theme.qml"
  PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

# 정적 QML 모듈(TbUi). ToolboxShell의 Loader가 qrc:/qt/qml/TbUi/ 경로로 읽는다.
qt_add_library(tb_ui STATIC)
qt_add_qml_module(tb_ui
  URI TbUi
  VERSION 1.0
  RESOURCE_PREFIX /qt/qml
  QML_FILES ${TB_QML_FILES}
)
target_link_libraries(tb_ui PUBLIC Qt6::Quick tb_backend)
if(TARGET Qt6::QuickControls2)
  target_link_libraries(tb_ui PUBLIC Qt6::QuickControls2)
endif()
if(TARGET Qt6::QuickDialogs2)
  target_link_libraries(tb_ui PUBLIC Qt6::QuickDialogs2)
endif()
