set(SHELL_QML_FILES
  "qml/Theme.qml"
  "qml/Sidebar.qml"
  "qml/MoveButton.qml"
  "qml/SidebarItem.qml"
  "qml/WindowControls.qml"
  "qml/ToolHost.qml"
  "qml/Main.qml"
  "qml/SidebarLoadBadge.qml"
  "qml/LoadToast.qml"
  "qml/TitleBarButton.qml"
  "qml/TitleBar.qml"
  "qml/ResizeEdges.qml"
)

foreach(qml_file IN LISTS SHELL_QML_FILES)
  get_filename_component(qml_name "${qml_file}" NAME)
  set_source_files_properties("${qml_file}"
    PROPERTIES QT_RESOURCE_ALIAS "${qml_name}")
endforeach()
set_source_files_properties("qml/Theme.qml"
  PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

# 단일 실행 파일: 왼쪽 사이드바(ToolboxShell) + 세 도구 화면(VpeUi/ApbUi/TopUi).
set(SHELL_APP_SOURCES
  "main.cpp"
  "ShellArgs.h"
  "ShellArgs.cpp"
  "FontSetup.h"
  "FontSetup.cpp"
  "ToolSetup.h"
  "ToolSetup.cpp"
  "ToolRegistry.h"
  "ToolRegistry.cpp"
  "WinFrameGeom.h"
  "WinFrameGeom.cpp"
  "WinFrameWinUtil.h"
  "WinFrameNative.h"
  "WinFrameNative.cpp"
  "WinFrameWin32.cpp"
  "WinFrameMax.cpp"
  "WinFrameHit.cpp"
  "WinFrameQmlHit.cpp"
)
if(WIN32)
  # .exe 아이콘 리소스는 qt_finalize_executable 전에 소스로 넣는다.
  list(APPEND SHELL_APP_SOURCES "app.rc")
endif()
qt_add_executable(verilog_toolbox MANUAL_FINALIZATION ${SHELL_APP_SOURCES})
qt_add_qml_module(verilog_toolbox
  URI ToolboxShell
  VERSION 1.0
  RESOURCE_PREFIX /qt/qml
  QML_FILES ${SHELL_QML_FILES}
  RESOURCES resources/icon.png resources/icon.ico
    resources/icons/port_ext_off.svg resources/icons/port_ext_on.svg
    resources/icons/top_gen_off.svg resources/icons/top_gen_on.svg
    resources/icons/tb_gen_off.svg resources/icons/tb_gen_on.svg
    resources/icons/stub_gen_off.svg resources/icons/stub_gen_on.svg
    resources/icons/hier_tree_off.svg resources/icons/hier_tree_on.svg
    resources/icons/signal_trace_off.svg resources/icons/signal_trace_on.svg
)
target_include_directories(verilog_toolbox PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
# Windows에서 더블 클릭 실행 시 콘솔(CMD) 창이 뜨지 않게 GUI 하위 시스템으로 만든다.
set_target_properties(verilog_toolbox PROPERTIES WIN32_EXECUTABLE TRUE)
# 정적 QML 모듈은 backing 타깃(vpe_ui)이 아니라 플러그인 타깃(vpe_uiplugin)을
# 링크해야 Qt가 Q_IMPORT_PLUGIN 초기화 객체와 qrc 리소스를 실행 파일에 넣는다.
if(NOT TARGET vpe_uiplugin OR NOT TARGET top_uiplugin
   OR NOT TARGET tb_uiplugin OR NOT TARGET stub_uiplugin
   OR NOT TARGET hier_uiplugin OR NOT TARGET st_uiplugin)
  message(FATAL_ERROR
    "정적 QML 플러그인 타깃 누락: vpe/top/tb/stub/hier/st_uiplugin")
endif()
target_link_libraries(verilog_toolbox PRIVATE
  toolbox_shared
  vpe_uiplugin vpe_backend vpe_core
  top_uiplugin top_backend top_core
  tb_uiplugin tb_backend tb_core
  stub_uiplugin stub_backend stub_core
  hier_uiplugin hier_backend hier_core
  st_uiplugin st_backend st_core
  Qt6::Core Qt6::Quick
)
if(TARGET Qt6::QuickControls2)
  target_link_libraries(verilog_toolbox PRIVATE Qt6::QuickControls2)
endif()
if(TARGET Qt6::QuickDialogs2)
  target_link_libraries(verilog_toolbox PRIVATE Qt6::QuickDialogs2)
endif()
qt_finalize_executable(verilog_toolbox)

# 프레임리스 창 프레임 기하(최대화 작업 영역·8방향 히트) 단위 테스트.
if(TOOLBOX_BUILD_TESTS AND TOOLBOX_GTEST_TARGETS)
  add_executable(shell_frame_tests "WinFrameGeomTest.cpp" "WinFrameGeom.cpp")
  target_include_directories(shell_frame_tests PRIVATE
                             "${CMAKE_CURRENT_SOURCE_DIR}")
  target_link_libraries(shell_frame_tests PRIVATE ${TOOLBOX_GTEST_TARGETS})
  add_test(NAME shell_frame_tests COMMAND shell_frame_tests)
endif()

# Windows 포터블 zip 최상위의 초경량 GUI 런처(콘솔 창 없음).
# 같은 폴더 app\verilog_toolbox_app.exe 를 실행만 한다. 다른 OS에서는 제외.
if(WIN32)
  # 런처(.exe)에도 실행 파일과 같은 아이콘 리소스를 임베드한다.
  add_executable(toolbox_launcher WIN32 "launcher_win.cpp" "launcher.rc")
  target_include_directories(toolbox_launcher PRIVATE
                             "${CMAKE_CURRENT_SOURCE_DIR}")
  set_target_properties(toolbox_launcher PROPERTIES
                        WIN32_EXECUTABLE TRUE)
endif()
