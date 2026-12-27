# verilog-toolbox — 빌드 안내

C++20 / CMake / Qt 6 Quick(QML) 프로젝트. Windows(MSVC 2022)와 Linux(GCC/Clang)에서 같은
CMake로 빌드한다. 외부 전송 기능이 없어 Qt Core와 Quick(+ 있으면 QuickControls2·
QuickDialogs2·Svg)만 사용하며 네트워크 모듈과 런타임 DLL은 필요 없다.

## 1. 폴더 구조

```
verilog-toolbox/
  CMakeLists.txt / CMakePresets.json / README_BUILD.md
  README.md / SECURITY.md / LICENSE
  docs/ADD_NEW_TOOL.md, docs/*.pdf
  deps/VERSIONS.md
  scripts/verify_code_rules.py, run_verilog_lint.py, run_apb_bit_tb.py
  shell/          main.cpp, ToolRegistry.h/.cpp, WorkspaceController.h/.cpp, WorkspaceLoad.cpp,
                  qml/(Main, SidebarItem, ToolHost, Theme, WorkspaceBar, WorkspaceButton)
  shared/         ToolboxMeta.h, WorkspaceState.h, ErrorHint.h, RecentFilesStore,
                  FileWatchGuard (STATIC 라이브러리 toolbox_shared)
  tools/
    port_extractor/
      core/       (GUI를 모르는 코어 vpe_core: types, reader, parser, validator,
                   exporter, file_guard, json, pipeline)
      ui/         backend/(vpe_backend: VpeAppController 등), qml/(Page + 위젯) → VpeUi
      cli/        port_extract.exe (타깃 vpe_cli)
      tests/      vpe_tests (fixtures/, expected/, test_*.cpp)
    apb_reg_generator/
      core/       (apb_core: types, parser, validator, generator)
      ui/         backend/(apb_backend: ApbAppController 등), qml/ → ApbUi
      tests/      apb_tests
    top_builder/
      core/       (top_core: types, parser, validator, matcher, generator, io, builder)
      ui/         backend/(top_backend: TopAppController 등), qml/ → TopUi
      tests/      top_tests (fixtures/*.xlsx 포함)
    tb_generator/
      core/       (tb_core: .v(vpe_core 재사용)·5열 .xlsx 파서, TB 스켈레톤 생성기)
      ui/         backend/(tb_backend: TbAppController), qml/ → TbUi
      tests/      tb_tests (fixtures/*.v, *.xlsx)
  third_party/    (오프라인 반입 의존성 소스 — 저장소에 포함하지 않음)
```

## 2. 0단계 — DRM 체크 (개발 전, 회사 PC)

문서 보안(DRM)으로 소스·Excel 파일이 암호화되어 있으면 `slang`, `libxlsxwriter`,
`OpenXLSX`가 파일을 읽지 못한다. 반입 전에 회사 PC에서 아래를 확인한다.

```powershell
# PowerShell: 파일 먼저 읽어보기 (암호문이면 첫 줄이 평문 module 이 아님)
$p = "C:\work\sample.v"
$head = [System.IO.File]::ReadAllBytes($p)[0..63]
[System.Text.Encoding]::ASCII.GetString($head)
```

- `module ...` 같은 평문이 보이면 그대로 진행한다.
- 깨진 문자/알 수 없는 헤더면 DRM 적용 파일이다 → 보안 담당 부서와 형식·예외를 먼저 협의한다.
- 같은 방식으로 `.xlsx`(zip 헤더 `PK`)도 확인한다.
- Excel 파일이 열려 있을 때 이름 변경이 막히는 동작은 `FileLockChecker`가 처리한다.

## 3. 의존성 오프라인 반입 (third_party/)

`deps/VERSIONS.md`의 버전·라이선스 표대로 인터넷이 되는 PC에서 받아 복사한다.
**의존성 반입 후 오프라인**으로 빌드하며, 루트 `CMakeLists.txt`가 `third_party/`를
(`TOOLBOX_DEPS_DIR`) **딱 한 번만** 로드하므로 세 도구가 같은 사본을 공유한다.
단, slang은 구성 단계의 FetchContent로 전이 의존성 **fmt 11.2.0·mimalloc v2.2.3**을
내려받으므로, 완전 오프라인 PC에서는 두 소스도 미리 받아 함께 반입한다
(`deps/VERSIONS.md`의 전이 의존성 절 참고).

```
third_party/
  slang/            (MIT,  CMake 프로젝트, target: slang / slang::slang)  — Port Extractor
  libxlsxwriter/    (BSD,  CMake 프로젝트, target: xlsxwriter)            — 도구 공통
  OpenXLSX/         (BSD,  CMake 프로젝트, target: OpenXLSX::OpenXLSX)    — 도구 공통
  googletest/       (BSD,  CMake 프로젝트, target: gtest_main)            — 테스트
```

- 의존성이 일부 없으면 해당 어댑터만 컴파일 스텁으로 빌드된다
  (`VPE_HAS_SLANG`, `VPE_HAS_XLSXWRITER`, `VPE_HAS_OPENXLSX`, `APB_HAS_XLSXWRITER`,
  `APB_HAS_OPENXLSX`, `TOP_HAS_OPENXLSX` 미정의). 순수 로직 단위 테스트는 의존성 없이도 실행된다.
  실제 실행에는 세 라이브러리가 모두 필요하다.
- Qt 6.5 이상(검증 기준 6.8.0 LTS)을 설치하고 `Qt6_DIR`를 지정한다.
  LGPL 조건에 맞춰 DLL 동적 링크를 유지한다. **Core와 Quick만 사용**한다.
  QML이 `QtQuick.Controls`를 쓰므로 QuickControls2, `QtQuick.Dialogs`를 쓰므로
  QuickDialogs2, Signal Tracer 이미지 미리보기·PNG 복사에 Svg가 있으면 함께 링크한다
  (셋 다 보통 Qt 설치본의 필수 모듈에 포함).

## 4. Windows MSVC 2022 빌드

```powershell
# 1) 구성 (msvc-release 프리셋은 TOOLBOX_BUILD_TESTS=ON)
#    프리셋 기본 Qt6_DIR는 C:/Qt/6.8.0/msvc2022_64/lib/cmake/Qt6 이다.
#    Qt를 다른 곳에 설치했으면 -DQt6_DIR=... 로 넘겨 덮어쓴다.
cmake --preset msvc-release
# cmake --preset msvc-release -DQt6_DIR="D:/Qt/6.8.0/msvc2022_64/lib/cmake/Qt6"

# 2) 빌드
cmake --build --preset msvc-release

# 3) 테스트 (GoogleTest 반입 시)
ctest --preset msvc-release --output-on-failure

# 4) 실행 파일
build\msvc-release\shell\Release\verilog_toolbox.exe
build\msvc-release\tools\port_extractor\cli\Release\port_extract.exe
build\msvc-release\tools\port_extractor\tests\Release\vpe_tests.exe
build\msvc-release\tools\apb_reg_generator\tests\Release\apb_tests.exe
build\msvc-release\tools\top_builder\tests\Release\top_tests.exe
build\msvc-release\tools\tb_generator\tests\Release\tb_tests.exe
```

- 디버그 빌드: `cmake --preset msvc-debug`, `cmake --build --preset msvc-debug`
- `third_party/`와 `build/`는 `.gitignore`에 들어 있다.
- 루트 옵션: `TOOLBOX_BUILD_GUI`(기본 ON), `TOOLBOX_BUILD_CLI`(기본 ON),
  `TOOLBOX_BUILD_TESTS`(기본 ON), `TOOLBOX_DEPS_DIR`(기본 `third_party`).

## 5. 포터블 `.zip` 패키징 (오프라인 PC 배포)

배포는 설치 파일이 아니라 **포터블 `.zip` 하나**다.

```powershell
# 1) Release로 구성·빌드
cmake --preset msvc-release
cmake --build --preset msvc-release

# 2) GUI 폴더에 Qt 런타임 배치 (QML 5개 모듈 디렉터리를 모두 지정)
cd build\msvc-release\shell\Release
windeployqt.exe --release verilog_toolbox.exe `
  --qmldir ..\..\..\..\shell\qml `
  --qmldir ..\..\..\..\tools\port_extractor\ui\qml `
  --qmldir ..\..\..\..\tools\apb_reg_generator\ui\qml `
  --qmldir ..\..\..\..\tools\top_builder\ui\qml `
  --qmldir ..\..\..\..\tools\tb_generator\ui\qml

# 3) CLI와 라이선스 문서를 같은 폴더에 복사
Copy-Item ..\..\..\tools\port_extractor\cli\Release\port_extract.exe .
Copy-Item ..\..\..\..\LICENSE, ..\..\..\..\README.md, ..\..\..\..\SECURITY.md .

# 4) 폴더를 zip으로 묶기 (7-Zip 예)
7z a ..\..\..\..\..\VerilogToolbox-1.0.0-win64.zip .\*
```

- zip에는 소스(`tools/`), `docs/`, `third_party/`, `build/`를 넣지 않는다.
- 배포 전 라이선스(Qt LGPL, slang MIT, libxlsxwriter/OpenXLSX/GoogleTest BSD)를 사내 절차로 확인한다.
- 인터넷이 끊긴 PC에서 압축을 풀고 `verilog_toolbox.exe`를 실행해 사이드바 전환과 세 도구를 확인한다.
- 사용자 설정은 레지스트리에만 저장되며 zip에는 들어가지 않는다.
  Port Extractor 설정은 기존 그대로 `HKCU\Software\SolSol\VerilogPortExtractor`에 저장된다.
- 정적 QML 모듈 `VpeUi`/`ApbUi`/`TopUi`/`TbUi`는 각각의 플러그인 타깃
  (`vpe_uiplugin`/`apb_uiplugin`/`top_uiplugin`/`tb_uiplugin`)을 `verilog_toolbox`에 링크해
  qrc 리소스와 `Q_IMPORT_PLUGIN` 초기화 객체를 포함한다.
- CLI만 배포할 때는 `port_extract.exe`와 Qt Core DLL, MSVC 런타임을 같은 폴더에 둔다.

### 경량 배포 포인트

- 원격 검사·전송 계층이 없어 Qt Network 모듈과 그 DLL을 링크·배포하지 않는다.
- Release 빌드는 CMake에서 최적화 옵션을 자동으로 켠다
  (MSVC `/O2 /Gy /Gw` + `/OPT:REF /OPT:ICF`, GCC `-ffunction-sections` + `--gc-sections`).
- 미리보기 단계에서는 Excel/TXT 파일을 만들지 않고, 저장 버튼을 누를 때만 임시 파일 쌍을 쓴다.

## 6. Linux GCC/Clang 빌드 (개발·검증용)

```bash
sudo apt install build-essential ninja-build qt6-base-dev qt6-declarative-dev \
     libgtest-dev zlib1g-dev

cmake --preset linux-gcc-release
cmake --build --preset linux-gcc-release
ctest --preset linux-gcc-release --output-on-failure
./build/linux-gcc-release/shell/verilog_toolbox
./build/linux-gcc-release/tools/port_extractor/cli/port_extract
# GUI 없이 QML 로드만 점검(창 없음, QML 경고 0줄이면 정상)
QT_QPA_PLATFORM=offscreen ./build/linux-gcc-release/shell/verilog_toolbox
```

- GUI 없이 CLI·테스트만: `-DTOOLBOX_BUILD_GUI=OFF`
- Port Extractor CLI·테스트만: `-DTOOLBOX_BUILD_GUI=OFF -DTOOLBOX_BUILD_CLI=ON`
- Linux에서는 CP949 한글 주석이 `?`로 대체된다(iconv 미사용). 한글 주석은 Windows 빌드를 쓴다.

## 7. 정적 검증

```bash
python3 scripts/verify_code_rules.py
```

줄 수 분포(90줄 이하), 80칸 초과, `if` 중첩 의심, expected JSON, CMake 소스 등록 일치,
폴더 구조, 금지 네트워크 토큰, `.gitignore` `/core` 규칙,
QML 모듈 URI/등록 URL, 컨텍스트 이름, CMake 타깃 이름, 전역 심볼 충돌, 창 루트 QML
단일성, 정적 QML 플러그인 링크·`RESOURCE_PREFIX /qt/qml`, Theme 속성/싱글턴, ToolHost
`Loader.Error` 처리, QML 레이아웃 import, C++ 인용 `#include` 경로, CMake 타깃 링크
그래프, expected JSON ↔ fixture 짝, `.gitattributes` PDF binary 규칙을 검사하고 모두
통과하면 `PASS`로 끝난다.

## 8. CI 워크플로 (`.github/workflows/`)

GitHub Actions 워크플로 두 개가 저장소에 있다. 앱 토큰에 `workflows` 권한이 없어
워크플로 파일 변경은 GitHub 웹에서 직접 커밋한다.

- `windows-build.yml`
  - `static-check`(ubuntu-latest): `python3 scripts/verify_code_rules.py`
  - `windows-build`(windows-2022): MSVC 2022 x64, Qt 6.8.0(`msvc2022_64`), `third_party/`
    캐시·반입(slang v9.0·libxlsxwriter v1.2.2·OpenXLSX v0.3.2·GoogleTest v1.15.2),
    zlib v1.3.1 정적 빌드 → `cmake --preset msvc-release` → 빌드 → `ctest --preset
    msvc-release`(4/4) → `windeployqt`(QML 5개 모듈, `tools/tb_generator/ui/qml` 포함) →
    `VerilogToolbox-win64` zip 아티팩트 업로드
- `verilog-lint.yml`
  - Ubuntu GCC 13, `TOOLBOX_BUILD_GUI=OFF`로 `apb_tests`·`top_tests`·`tb_tests` 빌드 →
    `LintDump.*`가 생성한 APB/Top/TB Verilog를 `scripts/run_verilog_lint.py`(`iverilog -g2001 -Wall`·
    `verilator --lint-only -Wall`, TB는 미사용 신호 경고만 예외)로 린트 →
    `scripts/run_apb_bit_tb.py` 비트 단위 시뮬레이션(W1C/RC/Reset 포함) →
    `apb-bit-tb-report`·`verilog-lint-dump` 아티팩트 업로드

로컬에 의존성을 반입한 PC는 같은 프리셋(`msvc-release`/`msvc-debug`,
`linux-gcc-release`/`linux-gcc-debug`)으로 빌드·`ctest`를 실행한다.

## 9. CI에서 컴파일·실행으로 확인하는 어댑터

`windows-build`와 `verilog-lint` 워크플로가 아래 어댑터를 실제로 컴파일·테스트한다.
- `SlangFrontend.cpp`, `SlangCollect*.cpp`, `SlangPortFill.cpp`, `SlangPortSource*.cpp`:
  slang v9.0 공개 API(`Driver`, `Compilation`, `PortSymbol`, `Type`, `SourceManager`).
- `Excel*.cpp` (VPE), `TemplateWriter`/`TemplateFormats` (APB): libxlsxwriter C API와 `lxw_error`.
- `PreviousReader.cpp`/`PreviousDetails.cpp`, `AddressMapReader`/`AddressSheetReader`,
  `ConnectionSheetReader`, Top Builder `Workbook*.cpp`: OpenXLSX v0.3.2 `XLDocument`/
  `XLWorksheet`. 시트는 `ws.rows()` 순차 행 읽기로 읽어 행 수 제곱에 비례하지 않으며,
  APB 시트 10,000행·VPE 이전 Excel/Top `Ports` 20,000행을 넘으면 오류(또는 경고)로 알린다.
- QML: `MultiEffect`(QtQuick.Effects), `qt_add_qml_module`의 `QT_RESOURCE_ALIAS`·
  `RESOURCE_PREFIX /qt/qml`, 정적 QML 플러그인 타깃(`vpe_uiplugin`, `apb_uiplugin`, `top_uiplugin`) 링크와
  `qrc:/qt/qml/<URI>/<Page>.qml` 지연 로드. 정적 QML 모듈을 플러그인 타깃 없이 backing
  타깃만 링크하면 MSVC `/OPT:REF`·정적 아카이브 링크에서 qrc/플러그인 초기화가 빠질 수 있다.
