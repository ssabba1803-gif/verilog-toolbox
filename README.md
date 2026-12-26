# Verilog Toolbox (verilog-toolbox)

RTL 설계 보조 도구를 **왼쪽 사이드바 메뉴** 하나로 묶은 통합 데스크톱 앱이다.
C++20 / CMake / Qt 6 Quick(QML), 다크 글래스모피즘(`#0B0B0D` + `#BFFF4A`) 테마다.
외부 전송·네트워크 계층 없이 **완전 오프라인**으로 동작하며 Qt Core와 Quick만 링크한다.

| 도구 | 화면 | 엔진(코어) | 하는 일 |
|---|---|---|---|
| **Port Extractor** | `PortExtractorPage.qml` (URI `VpeUi`) | `vpe_core` (+ CLI `vpe_cli` → `port_extract`) | Verilog `.v` 하나에서 최상위 모듈의 포트(방향·비트 폭·설명)를 추출해 미리보기·복사·Excel/TXT 저장 |
| **APB Reg Generator** | `ApbRegGeneratorPage.qml` (URI `ApbUi`) | `apb_core` | 2시트 Excel(Address Map · Signal Connection)을 검증하고 APB4 슬레이브 레지스터 맵의 순수 Verilog-2001 RTL 생성 |
| **Top Builder** | `TopBuilderPage.qml` (URI `TopUi`) | `top_core` | `su<숫자>_<모듈명>.xlsx` 폴더를 연결·검증해 하나의 순수 Verilog-2001 Top 모듈 생성 |

- 사용 설명서: [Verilog Toolbox Manual](docs/Verilog-Toolbox-Manual.pdf)
- 설계 개념 문서: [Port Extractor](docs/Verilog-Port-Extractor-Concept.pdf) ·
  [APB Reg Generator](docs/APB-Reg-Generator-Guide.pdf)
- 빌드 안내: [README_BUILD.md](README_BUILD.md) · 의존성 고정: [deps/VERSIONS.md](deps/VERSIONS.md)
- 새 도구 붙이기: [docs/ADD_NEW_TOOL.md](docs/ADD_NEW_TOOL.md)

## 화면과 사용 흐름

- 실행 파일은 하나(`verilog_toolbox`)다. 왼쪽 고정 폭 사이드바에 도구 메뉴가 나오고,
  활성 도구는 `#BFFF4A` 포인트로 강조된다.
- 도구 화면은 처음 열 때만 지연 로드(`ToolHost.qml`의 `Loader`)되고, 한 번 연 화면은
  `visible`만 바꿔 숨겨 둔다. **다른 도구에 다녀와도 입력·미리보기·검증 상태가 그대로 남는다.**
- 도구별 메인 화면은 `ApplicationWindow`가 아니라 `Item` 기반 페이지 컴포넌트라 창 안에
  창이 겹치지 않는다. 창(QML `ApplicationWindow`)은 셸 `shell/qml/Main.qml` 하나뿐이다.
- 세 도구의 컨트롤러는 서로 다른 컨텍스트 이름으로 등록된다 —
  `portExtractor`(VPE), `apbReg`(APB), `topBuilder`(Top Builder), `toolRegistry`(도구 목록),
  `toolboxMeta`(버전).

### Port Extractor 요약

- 입력은 `.v` **단일 파일**만 받는다(`.sv`/`.f`/include 폴더 거부). CP949/UTF-8 통일, CRLF 정규화.
- Verilog-2005 전용 정책: slang v9.0은 `v1800_2017`로 파싱하고 SystemVerilog 전용 문법은
  `VerilogPreflight` 사전 검사에서 오류로 거부한다.
- 최상위 모듈 포트만 추출한다. 후보가 여럿이면 임의로 고르지 않고 선택 팝업/`--top`을 요구한다.
- 비트 폭을 계산하지 못하면 숫자를 추측하지 않고 원래 식(`datawith`, `WIDTH+OFFSET`,
  `datawith*2`, `UNKNOWN`)을 그대로 Bit Depth 열에 보존한다.
- 미리보기 우선 UX: 3열 표(`Direction | Bit Depth | Signal Name`), `[Excel 저장]` 버튼으로만
  `.xlsx` + `_report.txt` 저장, 클립보드는 HTML 표 + TSV로 디자인 그대로 복사(수식 주입 방지).
  Excel의 `Ports` 시트는 오른쪽에 빈 `Top Net Name` · `Top Type` 2열을 함께 저장한다(Top Builder 입력용).
  미리보기와 복사 표는 3열 그대로 유지한다.
- 이전 같은 이름의 Excel이 있으면 추가/삭제/변경과 사용자가 고친 설명을 보존한다.
- CLI: `port_extract input.v [--top MODULE] [-D NAME=VALUE]...` (종료 코드 0/1/2).

### APB Reg Generator 요약

- 2시트 Excel 템플릿(`Address Map` · `Signal Connection`) 다운로드 → 채워서 열기(드래그 앤 드롭).
- 모듈명·비트 범위·방향·초기값·Read Only를 일괄 검증해 오류 목록 팝업으로 보여 주고,
  오류가 하나라도 있으면 RTL 생성을 차단한다.
- 생성 RTL은 APB4(`PSTRB[3:0]`, 리틀 엔디언 바이트 레인) 슬레이브 레지스터 맵의 순수 Verilog-2001이다.
- `Signal Connection`에 `input`/`output`을 적은 Signal만 외부 포트가 되고, 나머지는 내부
  `REG_<Signal>`로만 존재한다.

### Top Builder 요약

- 폴더(드래그 앤 드롭 또는 [폴더 열기])의 `su<숫자>_<모듈명>.xlsx`(숫자 오름차순)만 조립한다.
  모듈 타입 `<모듈명>`, 인스턴스명 `u_su<숫자>_<모듈명>`. 규칙에 맞지 않는 `.xlsx`는 목록에
  빨간색 “인식되지 않는 파일명 형식”으로 표시만 하고 제외한다.
- 입력 Excel은 5열 `Direction | Bit Depth | Signal Name | Top Net Name | Top Type`.
  3열 파일(`Top Net Name / Top Type` 없음), 빈칸, `inout`, 동일 네트의 타입·폭 불일치,
  드라이버 0/2개 이상, 한쪽만 연결된 `wire`는 모두 오류 팝업(파일·행·열·원인·조치)으로 차단한다.
- `NC`/상수 리터럴(`1'b0` 등)은 `Top Type` 빈칸/`nc`/`const` 허용 → `.port ()` / `.port (1'b0)`.
  계산 안 된 파라미터 폭(`WIDTH`, `datawith*2`)은 추정하지 않고 `[WIDTH-1:0]` 원문 그대로 출력하고
  헤더 주석 `// Parameters used: ...`에 나열한다.
- Top 모듈명 입력(기본 `top`) → `.v` 미리보기 → `[.v 저장]`(임시 파일 안전 교체·롤백).
  260자 초과 경로와 CP949로 표현할 수 없는 임시 경로는 명확한 오류로 알린다.

## 저장소 구조

```
verilog-toolbox/
├── CMakeLists.txt          # 단일 진입점: 의존성 1회 로드 + shared + tools/* + shell
├── CMakePresets.json       # msvc-release/debug, linux-gcc-release/debug
├── README.md / README_BUILD.md / SECURITY.md / LICENSE
├── deps/VERSIONS.md        # slang v9.0, libxlsxwriter v1.2.2, OpenXLSX v0.3.2, GoogleTest v1.15.2
├── shell/                  # 통합 셸: main.cpp, ToolRegistry, qml/(Main, SidebarItem, ToolHost, Theme)
├── shared/                 # 공통 헤더(ToolboxMeta.h) INTERFACE 타깃
├── tools/
│   ├── port_extractor/     # core/ (vpe_core), ui/ (vpe_backend + QML 모듈 VpeUi),
│   │                       # cli/ (vpe_cli → port_extract), tests/ (vpe_tests)
│   ├── apb_reg_generator/  # core/ (apb_core), ui/ (apb_backend + QML 모듈 ApbUi), tests/ (apb_tests),
│   │                       # tb/apb_bit_tb.v (비트 단위 APB4 write/read 테스트벤치)
│   └── top_builder/        # core/ (top_core), ui/ (top_backend + QML 모듈 TopUi), tests/ (top_tests)
├── docs/                   # ADD_NEW_TOOL.md, 사용자 매뉴얼·컨셉·가이드 PDF 3종
└── scripts/                # verify_code_rules.py, run_verilog_lint.py, run_apb_bit_tb.py
```

### 타깃·모듈 이름 (충돌 방지 규칙)

| 종류 | Port Extractor | APB Reg Generator | Top Builder | 셸 |
|---|---|---|---|---|
| 코어 라이브러리 | `vpe_core` (네임스페이스 `vpe`) | `apb_core` (`apb`) | `top_core` (`top`) | — |
| 백엔드 라이브러리 | `vpe_backend` (`VpeAppController`) | `apb_backend` (`ApbAppController`) | `top_backend` (`TopAppController`) | — |
| QML 모듈 URI | `VpeUi` | `ApbUi` | `TopUi` | `ToolboxShell` |
| QML 플러그인 타깃 | `vpe_uiplugin` | `apb_uiplugin` | `top_uiplugin` | (실행 파일 모듈) |
| Context property | `portExtractor` | `apbReg` | `topBuilder` | `toolRegistry`, `toolboxMeta` |
| 실행 파일 | `vpe_cli` → `port_extract` | — (라이브러리만) | — (라이브러리만) | `verilog_toolbox` |
| 테스트 | `vpe_tests` | `apb_tests` | `top_tests` | — |

공통 의존성(`slang`, `libxlsxwriter`, `OpenXLSX`, `GoogleTest`)은 루트 `CMakeLists.txt`가
`third_party/`에서 **딱 한 번만** 로드하고, `TOOLBOX_HAS_SLANG` / `TOOLBOX_HAS_XLSXWRITER` /
`TOOLBOX_HAS_OPENXLSX` / `TOOLBOX_GTEST_TARGETS`로 각 도구에 전달한다.

## 빌드 요약

```powershell
cmake --preset msvc-release
cmake --build --preset msvc-release
ctest --preset msvc-release --output-on-failure
```

- 필요 환경: CMake 3.24+, Visual Studio 17 2022(x64) 또는 Linux GCC 13, Qt 6.8.0 `msvc2022_64`
  (Core 필수, GUI는 Quick + QuickControls2/QuickDialogs2).
- 의존성은 인터넷 PC에서 받아 `third_party/`에 반입한다. **빌드 중 다운로드 없음.**
  세부 절차는 [README_BUILD.md](README_BUILD.md), 버전표는 [deps/VERSIONS.md](deps/VERSIONS.md).
- 실행 파일: `build\msvc-release\shell\Release\verilog_toolbox.exe`,
  CLI는 `build\msvc-release\tools\port_extractor\cli\Release\port_extract.exe`.

## 새 도구 추가하기

1. `tools/<tool>/` 아래에 `core/`, `ui/backend/`, `ui/qml/`, `tests/`, `CMakeLists.txt`를 만든다.
2. 고유 접두사(`xx_core`, `xx_backend`, `xx_ui`), 고유 QML URI(`XxUi`), 고유 컨텍스트
   이름(`xxController`), 고유 컨트롤러 클래스(`XxAppController`)를 쓴다.
3. 페이지 루트는 `ApplicationWindow`가 아닌 `Item`으로 만든다(`XxPage.qml`).
4. 루트 `CMakeLists.txt`에 `add_subdirectory(tools/<tool>)`를 한 줄 추가한다.
5. `shell/main.cpp`에 컨트롤러 생성→`setContextProperty`→`registry.add(...)` 한 줄,
   `shell/qml/Main.qml` 사이드바는 `toolRegistry.tools`를 그대로 그리므로 수정이 없다.
6. `python3 scripts/verify_code_rules.py`가 PASS인지 확인한다.

자세한 복사용 템플릿은 [docs/ADD_NEW_TOOL.md](docs/ADD_NEW_TOOL.md)에 있다.

## 정적 검증

```bash
python3 scripts/verify_code_rules.py
```

파일당 90줄 이하·80칸 이하·`if` 중첩 0·expected JSON(19개)·fixture 짝·CMake 소스
등록 일치·폴더 구조·금지 네트워크 토큰 0·`.github/workflows` 미포함·`.gitignore`의
`/core` 규칙·`.gitattributes` PDF binary·QML 모듈 URI/컨텍스트/타깃 이름 충돌 0·
정적 QML 플러그인 링크·`RESOURCE_PREFIX /qt/qml`·Theme 속성/싱글턴·ToolHost `Loader.Error`
처리·C++ 인용 `#include` 경로 해석·CMake 타깃 링크 그래프·도구 간 전역 심볼 충돌 0·
창 루트 QML 단일성을 검사하고 모두 통과하면 `PASS`(exit 0)로 끝난다.

## CI

`.github/workflows/`는 앱 토큰에 `workflows` 권한이 없어 저장소에 넣지 않는다.
대신 [README_BUILD.md](README_BUILD.md)의 “CI 워크플로 스니펫”을 GitHub 웹 편집기에서
직접 파일로 붙여넣어 사용한다. 정적 검사 스크립트는 의존성 없이 어디서나 돈다.

`verilog-lint` 워크플로는 `LintDump.*` 테스트가 생성한 APB RTL을 `iverilog`·`verilator`로
린트한 뒤 `python3 scripts/run_apb_bit_tb.py lint-dump/apb`로 비트 단위 write/read
시뮬레이션(walking-1/0, PSTRB, RO 보호, 입력 바이트 레인, 출력 포트)을 실행하고
`apb-bit-tb-report.md`를 Step Summary와 `apb-bit-tb-report` 아티팩트로 남긴다.
실행 옵션과 벡터 형식은 [tools/apb_reg_generator/tb/README.md](tools/apb_reg_generator/tb/README.md).

## 라이선스·보안

- 라이선스: [LICENSE](LICENSE) (MIT). 서드파티 라이선스는 [deps/VERSIONS.md](deps/VERSIONS.md).
- 보안 원칙과 취약점 제보: [SECURITY.md](SECURITY.md).
