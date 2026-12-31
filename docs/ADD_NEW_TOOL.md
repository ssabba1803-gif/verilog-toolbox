# 새 도구 추가 1장 가이드 (ADD_NEW_TOOL)

`verilog-toolbox`에 3번째·4번째 도구를 **별도로 코딩해 붙이는** 방법이다.
기존 세 도구(`port_extractor`, `apb_reg_generator`, `top_builder`)를 그대로 본뜨면 10분이면 붙는다.
아래 `<xx>` 자리에 새 도구의 소문자 접두사(예: `regdiff`), `<Xx>`에 대문자 접두사
(예: `RegDiff`)를 넣는다.

## 0. 지켜야 할 충돌 방지 규칙

| 항목 | 규칙 | 예 |
|---|---|---|
| CMake 타깃 | 도구 접두사 필수, 기존 이름 금지 | `xx_core`, `xx_backend`, `xx_ui`, `xx_tests`, `xx_cli` |
| C++ 네임스페이스 | 코어는 자기 네임스페이스 하나 | `namespace xx { ... }` |
| 전역 클래스 | 컨트롤러는 `<Xx>AppController` (전역 `AppController` 금지) | `RegDiffAppController` |
| QML 모듈 URI | 도구당 하나, 기존 URI 금지 | `XxUi` |
| QML 플러그인 타깃 | 자동 생성되는 `<xx>_uiplugin`을 셸에 링크 | `xx_uiplugin` |
| QML 페이지 | 루트는 `Item` — `ApplicationWindow`/`Window` 금지 | `XxPage.qml` |
| Context property | 도구 전용 이름, `app` 금지 | `xxController` |
| 의존성 | `add_subdirectory(third_party/...)` 금지 — 루트가 한 번만 로드 | `TOOLBOX_HAS_*` 사용 |
| 코드 규칙 | 파일 ≤90줄, 80칸, `if` 중첩 금지, 모든 코드 파일 CMake 등록 | verify 스크립트 |

## 1. 폴더 만들기

```
tools/<xx>/
├── CMakeLists.txt
├── core/            # Qt·GUI 몰라도 되는 순수 로직 (xx_core 정적 라이브러리)
│   └── CMakeLists.txt
├── ui/
│   ├── CMakeLists.txt
│   ├── backend/     # XxAppController.h/.cpp (+ 모델)  → xx_backend
│   └── qml/         # Theme.qml, ... , XxPage.qml      → QML 모듈 XxUi
├── cli/             # (선택) xx_cli 실행 파일
└── tests/           # (선택) xx_tests, if(NOT TOOLBOX_GTEST_TARGETS) return()
```

- `core` 안은 `core/<module>/<file>` 2단 구조(예: `core/parser/Foo.cpp`).
- `ui` 안은 `ui/backend/<file>`, `ui/qml/<file>` 평면 구조.

## 2. `tools/<xx>/CMakeLists.txt`

```cmake
add_subdirectory(core)
if(TOOLBOX_BUILD_GUI)
  add_subdirectory(ui)
endif()
if(TOOLBOX_BUILD_TESTS)
  add_subdirectory(tests)
endif()
```

## 3. `core/CMakeLists.txt` — 의존성은 루트가 로드한 것을 쓰기만 한다

```cmake
set(XX_CORE_SOURCES
  "types/Foo.h"
  "parser/Foo.cpp"
)
add_library(xx_core STATIC ${XX_CORE_SOURCES})
target_include_directories(xx_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(xx_core PUBLIC Qt6::Core)   # Qt 불필요하면 생략

if(TOOLBOX_HAS_OPENXLSX)
  target_compile_definitions(xx_core PRIVATE XX_HAS_OPENXLSX)
  target_link_libraries(xx_core PRIVATE OpenXLSX::OpenXLSX)
endif()
if(TOOLBOX_HAS_XLSXWRITER)
  target_compile_definitions(xx_core PRIVATE XX_HAS_XLSXWRITER)
  target_link_libraries(xx_core PRIVATE xlsxwriter)
endif()
```

루트 `CMakeLists.txt`가 이미 `slang`/`libxlsxwriter`/`OpenXLSX`/`GoogleTest`를
`third_party/`에서 한 번 로드하고 `TOOLBOX_HAS_SLANG`, `TOOLBOX_HAS_XLSXWRITER`,
`TOOLBOX_HAS_OPENXLSX`, `TOOLBOX_GTEST_TARGETS`를 만들어 둔다. 새 도구에서
`add_subdirectory("${...}/third_party/...")`를 다시 부르면 안 된다.

## 4. `ui/CMakeLists.txt` — 백엔드 + 정적 QML 모듈

```cmake
set(XX_BACKEND_SOURCES
  "backend/XxAppController.h"
  "backend/XxAppController.cpp"
)
add_library(xx_backend STATIC ${XX_BACKEND_SOURCES})
target_include_directories(xx_backend PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(xx_backend PUBLIC xx_core Qt6::Core Qt6::Quick)

set(XX_QML_FILES
  "qml/Theme.qml"
  "qml/XxPage.qml"
)
foreach(qml_file IN LISTS XX_QML_FILES)
  get_filename_component(qml_name "${qml_file}" NAME)
  set_source_files_properties("${qml_file}"
    PROPERTIES QT_RESOURCE_ALIAS "${qml_name}")
endforeach()
set_source_files_properties("qml/Theme.qml"
  PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_library(xx_ui STATIC)
qt_add_qml_module(xx_ui
  URI XxUi
  VERSION 1.0
  RESOURCE_PREFIX /qt/qml
  QML_FILES ${XX_QML_FILES}
)
target_link_libraries(xx_ui PUBLIC Qt6::Quick xx_backend)
if(TARGET Qt6::QuickControls2)
  target_link_libraries(xx_ui PUBLIC Qt6::QuickControls2)
endif()
if(TARGET Qt6::QuickDialogs2)
  target_link_libraries(xx_ui PUBLIC Qt6::QuickDialogs2)
endif()
```

- 모든 QML 파일에 `QT_RESOURCE_ALIAS <파일명>`을 붙이고 `RESOURCE_PREFIX /qt/qml`을
  명시해야 리소스 경로가 (Qt 정책 기본값과 무관하게) `qrc:/qt/qml/XxUi/<파일명>.qml`이
  된다. `Theme.qml`은 `pragma Singleton` + `QT_QML_SINGLETON_TYPE TRUE`.
- `qt_add_qml_module`은 정적 라이브러리용 플러그인 타깃 `xx_uiplugin`(클래스
  `XxUiPlugin`)을 자동으로 만든다. 셸은 backing 타깃 `xx_ui`가 아니라 이 플러그인
  타깃을 링크해야 Qt가 `Q_IMPORT_PLUGIN` 초기화 객체와 qrc 리소스를 실행 파일에
  남긴다. `main.cpp`에 `Q_IMPORT_QML_PLUGIN`을 또 적을 필요는 없다(플러그인 타깃의
  초기화 객체가 이미 포함한다).
- `Theme.qml`·`GlassPanel.qml`·`PillButton.qml` 등은 기존 도구의 파일을 복사해 쓴다
  (모듈 URI가 다르므로 이름이 같아도 충돌하지 않는다). `Theme` 속성도 도구별로
  정의해야 한다(`verify_code_rules.py`가 `Theme.<속성>` 존재를 검사).

## 5. QML 페이지 — 창이 아니라 `Item`

`qml/XxPage.qml`은 `ApplicationWindow`가 아니라 `Item` 루트로 만든다.

```qml
import QtQuick
import QtQuick.Controls

Item {
  id: page
  property var ui: xxController.ui
  Backdrop { anchors.fill: parent }
  Column {
    anchors.fill: parent
    anchors.margins: 24
    spacing: 16
    Text { text: "새 도구"; color: Theme.textMain; font.pixelSize: 18 }
    // ... 화면 UI. C++ 호출은 xxController.xxx()로 한다 (app. 금지)
  }
}
```

- 셸의 `ToolHost.qml`이 `Loader { source: "qrc:/qt/qml/XxUi/XxPage.qml" }`로 지연
  로드하고, 한 번 연 뒤에는 `visible`만 바꿔 상태를 유지한다.
- 페이지 안에 떠 있는 팝업은 `Item` 오버레이(예: `ModuleChoiceDialog.qml`)로 만든다.
  `ApplicationWindow`/`Window`를 새로 만들지 않는다.

## 6. 백엔드 컨트롤러 — 고유 클래스 이름 + `Q_INVOKABLE`

```cpp
// ui/backend/XxAppController.h
#pragma once
#include <QObject>
#include <QVariantMap>

class XxAppController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
 public:
  explicit XxAppController(QObject* parent = nullptr);
  QVariantMap ui() const { return ui_; }
  Q_INVOKABLE void run(const QString& path);
 signals:
  void uiChanged();
 private:
  QVariantMap ui_;
};
```

`ui`는 `QVariantMap` 하나만 노출하고 QML은 `xxController.ui.xxx`로 읽는다(기존 패턴).

## 7. 셸에 등록 — 세 곳만 고친다

1. 루트 `CMakeLists.txt` — `add_subdirectory(tools/apb_reg_generator)` 아래에 한 줄:

```cmake
add_subdirectory(tools/<xx>)
```

2. `shell/main.cpp` — 컨트롤러를 만들고 컨텍스트와 도구 목록에 넣는다:

```cpp
XxAppController xxController;
registry.add("xx", "Xx Tool", "한 줄 설명",
             "qrc:/qt/qml/XxUi/XxPage.qml");
engine.rootContext()->setContextProperty("xxController", &xxController);
```

3. `shell/CMakeLists.txt` — 링크 목록에 `xx_ui`가 아니라 플러그인 타깃을 추가:

```cmake
target_link_libraries(verilog_toolbox PRIVATE xx_uiplugin xx_backend xx_core)
```

   (정적 QML 모듈의 플러그인 타깃이 없으면 configure 단계에서 멈추도록
   `if(NOT TARGET xx_uiplugin) message(FATAL_ERROR ...)`를 함께 둔다.)

사이드바(`shell/qml/Main.qml`)는 `toolRegistry.tools`를 그대로 반복하므로 **고칠 필요가 없다.**
`registry.add(...)`의 4번째 인자 URL은 `scripts/verify_code_rules.py`가 URI 선언과 실제
QML 파일 존재를 자동으로 대조한다.

## 8. 테스트(선택)

```cmake
# tools/<xx>/tests/CMakeLists.txt
if(NOT TOOLBOX_GTEST_TARGETS)
  message(WARNING "GoogleTest 없음: xx_tests 생략")
  return()
endif()
add_executable(xx_tests "test_xx.cpp")
target_link_libraries(xx_tests PRIVATE xx_core ${TOOLBOX_GTEST_TARGETS})
add_test(NAME xx_tests COMMAND xx_tests)
```

## 9. 마무리 체크리스트

- [ ] `python3 scripts/verify_code_rules.py` → `PASS`
      (줄 수·80칸·if 중첩·CMake 등록·폴더 구조·금지 토큰·URI/컨텍스트/타깃/전역 심볼
      충돌·창 루트 QML 단일성 자동 검사)
- [ ] 새 파일이 모두 도구 안 `CMakeLists.txt`에 등록됐는가
- [ ] `qt_add_qml_module`에 `RESOURCE_PREFIX /qt/qml`을 넣었는가
- [ ] 셸이 backing 타깃 `xx_ui` 대신 플러그인 타깃 `xx_uiplugin`을 링크하는가
- [ ] QML이 `app.`이 아닌 자기 컨텍스트 이름만 쓰는가
- [ ] `third_party/`를 다시 `add_subdirectory`하지 않았는가
- [ ] 페이지 루트가 `Item`이고 `ApplicationWindow`는 `shell/qml/Main.qml` 하나뿐인가
- [ ] `CMakePresets.json`의 프리셋 그대로 `cmake --preset msvc-release` 구성이 되는가
- [ ] `docs/`와 `README.md`의 도구 표에 한 줄 추가
