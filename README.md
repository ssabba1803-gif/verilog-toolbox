# Verilog Toolbox (verilog-toolbox)

RTL 설계 보조 도구를 **왼쪽 사이드바 메뉴** 하나로 묶은 통합 데스크톱 앱이다.
C++20 / CMake / Qt 6 Quick(QML), 다크 글래스모피즘(`#0B0B0D` + LG 레드 `#A50034`, 밝은 강조 `#E03E63`) 테마다.
외부 전송·네트워크 계층 없이 **의존성 반입 후 오프라인**으로 동작하며 Qt Core와 Quick(+ 있으면 QuickControls2·QuickDialogs2·Svg; Svg가 있으면 Signal Tracer PNG 복사 활성)만 링크한다.

| 도구 | 화면 | 엔진(코어) | 하는 일 |
|---|---|---|---|
| **Port Extractor** | `PortExtractorPage.qml` (URI `VpeUi`) | `vpe_core` (+ CLI `vpe_cli` → `port_extract`) | Verilog `.v` 하나 또는 폴더(하위 `.v`/`.sv` 일괄)에서 최상위 모듈의 포트(방향·비트 폭·설명)를 추출해 미리보기·복사·Excel/TXT 저장 |
| **APB Reg Generator** | `ApbRegGeneratorPage.qml` (URI `ApbUi`) | `apb_core` | 2시트 Excel(Address Map · Signal Connection)을 검증하고 APB4 슬레이브 레지스터 맵의 순수 Verilog-2001 RTL 생성 |
| **Top Builder** | `TopBuilderPage.qml` (URI `TopUi`) | `top_core` | `su<숫자>_<모듈명>.xlsx` 폴더를 연결·검증해 하나의 순수 Verilog-2001 Top 모듈 생성 |
| **TB Generator** | `TbGeneratorPage.qml` (URI `TbUi`) | `tb_core` (vpe_core 재사용) | `.v` 또는 5열 Ports `.xlsx`에서 테스트벤치 스켈레톤 `tb_<모듈>.v` 자동 생성 |
| **Bypass Module Builder** | `BypassPage.qml` (URI `BypassUi`) | `bypass_core` | 5/6열 `Bypass` `.xlsx`에서 지정 포트 직결·`PREADY=1`·나머지 0 대체 모듈 `<모듈명>_bypass.v` 생성 |
| **Memory Wrapper Generator** | `MemPage.qml` (URI `MemUi`) | `mem_core` | 메모리 Excel(`SRAM_1P`·`SRAM_2P`·`ROM`·`SDRAM`·`DRAM`)에서 `` `ifdef FPGA_MEM `` 분기 래퍼 `.v`·Vivado IP Tcl·ROM `.hex ↔ .coe` 생성 |
| **Hierarchy Extractor** | `HierPage.qml` (URI `HierUi`) | `hier_core` (내장 slang v9.0) | 폴더·`.f`·파일 → 전체 계층 4시트 Excel(`전체 계층 표`·`트리 보기`·`요약·점검`·`미연결 파일`), 트리 `.txt`, 사용 파일 `.f`, 폴더 전체 문법 검사 `.txt` |
| **Signal Tracer** | `StPage.qml` (URI `StUi`) | `st_core` (hier_core 캐시 공유 + SVG·PPTX 엔진) | 신호명(비트 슬라이스 포함)으로 Driver·Load·Top In/Out 연결 추적 → 4:3 LG 스타일 미리보기 · PPT 도형 복사(SVG) · PNG 복사 · 네이티브 편집 가능 `.pptx` 저장 |

- 사용 설명서: [Verilog Toolbox Manual](docs/Verilog-Toolbox-Manual.pdf)
- 설계 개념 문서: [Port Extractor](docs/Verilog-Port-Extractor-Concept.pdf) ·
  [APB Reg Generator](docs/APB-Reg-Generator-Guide.pdf)
- 빌드 안내: [README_BUILD.md](README_BUILD.md) · 의존성 고정: [deps/VERSIONS.md](deps/VERSIONS.md)
- 새 도구 붙이기: [docs/ADD_NEW_TOOL.md](docs/ADD_NEW_TOOL.md)

## 화면과 사용 흐름

- 실행 파일은 하나(`verilog_toolbox`)다. 왼쪽 고정 폭 사이드바에 도구 메뉴가 나오고,
  활성 도구는 LG 레드(`#A50034`)와 밝은 레드(`#E03E63`) 포인트로 강조된다.
- 도구 화면은 처음 열 때만 지연 로드(`ToolHost.qml`의 `Loader`)되고, 한 번 연 화면은
  `visible`만 바꿔 숨겨 둔다. **다른 도구에 다녀와도 입력·미리보기·검증 상태가 그대로 남는다.**
- 도구별 메인 화면은 `ApplicationWindow`가 아니라 `Item` 기반 페이지 컴포넌트라 창 안에
  창이 겹치지 않는다. 창(QML `ApplicationWindow`)은 셸 `shell/qml/Main.qml` 하나뿐이다.
- 도구별 컨트롤러는 서로 다른 컨텍스트 이름으로 등록된다 —
  `portExtractor`(VPE, 폴더 일괄 화면은 `portExtractor.folder`), `apbReg`(APB),
  `apbDiffer`(APB 맵 비교), `topBuilder`(Top Builder), `tbController`(TB Generator),
  `bypassBuilder`(Bypass Module Builder), `memWrapper`(Memory Wrapper Generator),
  `hierExtractor`(Hierarchy Extractor), `signalTracer`(Signal Tracer),
  `workspace`(작업 상태 저장·불러오기),
  `toolRegistry`(도구 목록), `toolboxMeta`(버전).
- **사이드바 메뉴명은 전체 영어**다: `Port Extractor` · `APB Reg Generator` ·
  `Top Builder` · `TB Generator` · `Bypass Module Builder` ·
  `Memory Wrapper Generator` · `Hierarchy Extractor` · `Signal Tracer`
  (부제는 쉬운 한국어 유지).
- **사이드바 순서 변경**: 각 항목에 마우스를 올리면 오른쪽에 `↑`/`↓` 버튼이 나오고,
  누르면 바로 위/아래 항목과 자리가 바뀐다(선택된 도구는 그대로 유지). 바뀐 순서는
  `QSettings`(`HKCU\Software\SolSol\VerilogToolbox`, 키 `sidebar/order`)에 자동 저장돼
  다음 실행 때 복원되며, 저장 순서에 없는 새 도구는 뒤에 붙고 모르는 ID는 무시한다.
  순서를 바꾸면 사이드바 아래 `[↺ 사이드바 순서 초기화]`가 나타나 기본 순서로 되돌린다.

### 공통 UX — 최근 파일 · 자동 다시 읽기 · 3단 오류 안내

- 사이드바 각 도구 상단의 `최근 파일 ▾`(Port Extractor 첫 화면은 제거): 도구별 최대 10개를 QSettings에 저장하고 파일명은
  진하게, 경로는 흐리게 보여 준다. 없는 파일은 `(이동/삭제됨)`으로 표시하며 클릭하면
  목록에서 정리하고 안내한다.
- `엑셀이 바뀌면 자동 다시 읽기`(Port Extractor는 `파일이 바뀌면 자동 다시 읽기`) 토글:
  `QFileSystemWatcher` + 디바운스 + 크기·mtime 연속 2회 동일·읽기 가능 확인(부분 쓰기 방어)
  뒤에만 다시 읽고 방금 다시 읽은 시각을 상태 문구로 보여 준다.
- 모든 사용자 오류는 `shared/ErrorHint.h`로 `[Verilog 코드 수정]` / `[Excel 파일 수정]` /
  `[설정 확인]` / `[PC 환경 확인]` / `[프로그램 점검 필요]` 배지 + 위치 + 원인 +
  `해결:` 한 줄을 붙인다. 내부 예외는 `[프로그램 점검 필요]`로 분류한다.

### Port Extractor 요약

- 입력은 `.v` **단일 파일**(드래그 앤 드롭/`[파일 선택]`) 또는 **폴더 일괄**을 받는다.
  단일 파일 열기와 CLI는 기존대로 `.v`만 받고 `.sv`/`.f`/include는 거부한다. CP949/UTF-8 통일, CRLF 정규화.
- Verilog-2005 전용 정책: slang v9.0은 `v1800_2017`로 파싱하고 SystemVerilog 전용 문법은
  `VerilogPreflight` 사전 검사에서 오류로 거부한다.
- 최상위 모듈 포트만 추출한다. 후보가 여럿이면 임의로 고르지 않고 선택 팝업/`--top`을 요구한다.
- 비트 폭을 계산하지 못하면 숫자를 추측하지 않고 원래 식(`datawith`, `WIDTH+OFFSET`,
  `datawith*2`, `UNKNOWN`)을 그대로 Bit Depth 열에 보존한다. 폭 식은 Verilog-2005
  연산자(`+ - * / % **` 거듭제곱, 괄호, 상수 `$clog2`)를 평가해 계산한다.
- 미리보기 우선 UX: 6열 표(`Direction | Bit Depth | Signal Name | Top Net Name | Top Type | Connected To`),
  `[Excel 저장]` 버튼으로만 `.xlsx` + `_report.txt` 저장, 클립보드는 HTML 표 + TSV로 디자인 그대로
  복사(수식 주입 방지). Excel의 `Ports` 시트는 A~F열 6열을 저장한다(Top Builder 입력용 D·E열 유지).
  Top 미연동이면 Top 열은 빈칸이고 클립보드 복사는 기존 3열 그대로다. Excel 저장은 260자 초과 경로를
  명확한 오류로 거부한다.
- **Top Verilog 연동**(`[Top 파일 선택]`): Top 변수명·방향을 `Top Net Name` · `Top Type`에 자동으로 채우고,
  `Top Type`이 `wire`(내부 넷)이면 같은 넷(비트 슬라이스·부분 비트 포함)에 물린 다른 인스턴스 경로를
  `Connected To`에 적는다(`u_b, u_c` 쉼표 구분, 자기 자신 제외, 없으면 `미연결`). `input`/`output`/`inout`/`const`는
  빈칸이다. 같은 모듈이 여러 번 인스턴스되면 상단 선택기로 인스턴스를 고르고, 기본 저장 파일명은
  `<인스턴스명>.xlsx`(금지 문자는 `_`)로 즉시 바뀐다(Top 미연동이면 기존 `<stem>_ports.xlsx`).
- **저장 폴더 지정**: 결과 화면의 저장 막대에서 현재 저장 폴더·파일명을 보고 `[저장 폴더 변경]`으로 바꾼다
  (`QSettings`에 기억, `[기본 폴더]`로 입력 파일 폴더 복원).
- 이전 같은 이름의 Excel이 있으면 추가/삭제/변경과 사용자가 고친 설명을 보존한다. 이전 Excel의
  `Ports`·`Details` 시트는 20,000행 상한(초과 시 경고 후 비교 없이 저장)이고, 4열 헤더가
  `Description`인 구형 시트도 읽는다.
- 첫 화면에는 `최근 파일 ▾`과 `버전 비교`(Port Diff)가 없다(2026-12-27 요청으로 제거).
- **`[폴더 열기]`/폴더 드래그 일괄 추출**: 폴더를 넣으면 하위(재귀) `.v`/`.sv`를 스캔해
  미리보기 목록을 보여 준다. 인식 파일은 LG 레드 강조 + `✔ .v/.sv 인식` 배지 + 체크박스
  기본 ON, 비인식 파일(`.xlsx`·`.txt`·`.pdf` 등)은 흐리게 + 제외 사유와 함께 체크 불가.
  `[일괄 Excel 저장]`은 체크한 파일마다 6열 `Ports` `.xlsx`(`<stem>_ports.xlsx`) 하나만
  기본 출력 폴더(처음엔 선택한 폴더, `[출력 폴더 변경]`으로 지정 가능)에 저장한다
  (같은 이름은 `_2`·`_3`). `.sv`는 일괄 추출에서만 확장자를 허용하되 내용은 기존
  Verilog-2005 검사(preflight)를 그대로 통과해야 한다. 파싱·저장 실패 파일은 건너뛰고
  `성공 N건 / 실패 M건` 요약과 실패 사유 3단 오류 배지(`[Verilog 코드 수정]`/`[PC 환경 확인]`)를 보여 준다.
- **폴더 Top 자동 매칭**: 폴더 안에 Top과 서브모듈들이 같이 있으면 폴더 전체를 해석해 미인스턴스 모듈을
  Top 후보(하위 많은 순)로 자동 감지하고, 상단 드롭다운으로 다른 후보나 `미사용`을 고를 수 있다.
  Top이 정해지면 Top의 직계 자식 인스턴스마다 `<인스턴스명>.xlsx`로 따로 뽑고(같은 모듈의 `u_ch0`·`u_ch1`도
  각각), 각 Excel에 `Top Net Name` · `Top Type` · `Connected To`를 자동으로 채운다. Top 기준 파일은
  미리보기에서 `Top 기준 파일 (제외)` 배지(체크 불가)로 빼고, Top에 인스턴스되지 않은 파일은
  `Top 미매칭` 배지와 함께 `<파일명>_ports.xlsx`로 기본 추출한다. 미리보기 행에 매칭 배지와
  저장될 파일명(`→ u_ch0.xlsx, u_ch1.xlsx`)을 함께 보여 준다.
- CLI: `port_extract input.v [--top MODULE] [--top-file TOP.v] [--out DIR|FILE.xlsx] [-D NAME=VALUE]...`
  (종료 코드 0/1/2). `--top-file`만 주면 기본 출력 파일명이 `<인스턴스명>.xlsx`로 바뀌고,
  `--out DIR`은 저장 폴더, `--out FILE.xlsx`는 저장 파일명까지 지정한다.

### APB Reg Generator 요약

- 2시트 Excel 템플릿(`Address Map` · `Signal Connection`) 다운로드 → 채워서 열기(드래그 앤 드롭).
- 모듈명·비트 범위·방향·초기값·Read Only를 일괄 검증해 오류 목록 팝업으로 보여 주고,
  오류가 하나라도 있으면 RTL 생성을 차단한다.
- 생성 RTL은 APB4(`PSTRB[3:0]`, 리틀 엔디언 바이트 레인) 슬레이브 레지스터 맵의 순수 Verilog-2001이다.
- `Signal Connection`에 `input`/`output`을 적은 Signal만 외부 포트가 되고, 나머지는 내부
  `REG_<Signal>`로만 존재한다.
- `[C 헤더 저장(.h)]`: 펌웨어 전달용 순수 C99 헤더(`#ifndef <MODULE>_REGS_H`)로 워드 바이트
  오프셋(`0x000`~`0x1FC`)과 레지스터/신호별 `_ADDR · _SHIFT · _MASK · _INIT · _RO` 매크로를
  만든다. 리틀 엔디언 바이트 레인(`addr 0~3 = AA,BB,CC,DD ↔ 0xDDCCBBAA`)과 input의
  빅엔디언 2주소 조립 규칙을 주석으로 명시한다.
- `[사양서 저장]`: 인쇄용 라이트 HTML(`.html`, 인쇄→PDF) 또는 Markdown(`.md`) 표로 레지스터
  사양서를 생성한다(워드 오프셋·레인·비트 범위·신호·방향/`REG_*`·Read Only·초기값, HTML 이스케이프).
- `[시뮬레이션 검증]` 토글(기본 OFF)과 `[시뮬레이션 실행]`: 로컬 `iverilog`/`vvp`가 있으면
  임시 폴더에서 RTL + 자동 비트 단위 TB(리셋·walking-1/0·`PSTRB` 마스크·RO 보호)를 컴파일·실행해
  PASS/FAIL 팝업(복사 가능)을 띄운다. 도구가 없으면 안내 팝업만 띄우고 RTL 생성·저장은 그대로 동작한다.
- Excel 입력은 Windows 한글/비ASCII 경로(8.3 짧은 경로 → 임시 복사본)와 260자 제한을 명확한 오류로 처리한다.
- 시트 읽기 한도: `Address Map`은 2~513행(주소 0~511)만 유효하며 514행 이후 내용이나 두 시트
  어느 쪽이든 10,000행 상한을 넘는 행 노드가 있으면 조용히 버리지 않고 오류로 보고한다.
- 선택 열 `Access`(F열) · `Reset`(G열): 빈칸이면 기존 `Read Only`(O→RO, X→RW)와
  Initial Value(DEC)를 그대로 쓴다(100% 하위 호환). `RW`(읽고 쓰기) · `RO`(읽기 전용) ·
  `W1C`(1 쓰면 0으로 초기화) · `RC`(읽으면 0으로 초기화)를 지원한다. `Reset`은 0~255,
  `0x00~0xFF`, `8'h00~8'hFF`를 받고 잘못된 형식·범위 초과는 오류로 막는다.
  W1C + `input` 신호는 입력이 1일 때 하드웨어 set, 1 쓰기로 클리어한다(읽기는 저장값).
  RTL · C 헤더(`_W1C`/`_RC`/`_INIT`) · 사양서 · 비트 TB까지 같은 규칙을 반영한다.
- `[맵 비교]`(Register Diff): 예전/새 Address Map `.xlsx`를 비교해 `추가 · 삭제 · 주소 이동 ·
  속성 변경 · 리셋 변경 · 방향 변경`을 색+한글 배지로 보여 주고, C 헤더 매크로의
  추가/변경/삭제와 `C 헤더 영향 있음` 여부를 요약한다.

### TB Generator 요약

- ① `.v`(기존 `vpe_core` 파서 재사용) 또는 Port Extractor 5열 `.xlsx` 열기 →
  ② 클럭·리셋 자동 인식(이름 수정 · 액티브 레벨 토글) → ③ 미리보기 → ④ `tb_<모듈>.v` 저장
  순서를 한 화면에 보여 준다.
- 순수 Verilog-2001 테스트벤치 틀: `` `timescale 1ns/1ps ``, `CLK_PERIOD`, 클럭
  `always #(CLK_PERIOD/2) clk <= ~clk;`, 리셋 액티브 로우/하이 시퀀스, `reg`/`wire` 선언,
  수식 폭 파라미터 기본값(8), DUT 인스턴스 연결, `$dumpfile`/`$dumpvars`,
  `apply_reset` · `wait_cycles` 태스크. 클럭·리셋이 없으면 내부 `tb_clk`·대기 태스크를 만든다.
- 생성된 `.v`는 `iverilog -g2001`와 `verilator --lint-only` 린트 대상에 포함된다.

### Bypass Module Builder 요약

- ① Excel(`.xlsx`) 열기(또는 `[템플릿 다운로드]`) → ② Verilog 미리보기 →
  ③ `<모듈명>_bypass.v` 저장, 3단계를 한 화면에 보여 준다. 규칙은 Excel의 `Bypass`
  칸으로 지정하고 Verilog 미리보기에 바로 반영된다.
- 입력은 **Excel(`.xlsx`) 전용**이다(2026-12-27 사용자 요청으로 `.v` 입력 제거).
  기존 5열 Ports `.xlsx`(`Direction | Bit Depth | Signal Name | Top Net Name | Top Type`)를
  그대로 읽고(100% 하위 호환) 선택 F열 `Bypass`를 규칙으로 쓴다. `.v`를 열면
  `[설정 확인]`으로 “Excel(.xlsx) 파일만 지원합니다. Port Extractor에서 5열 Excel로
  내보낸 뒤 열어 주세요.”를 안내한다.
- `Bypass` 규칙(output 행 기준):
  - 다른 `input` 포트 이름 → `assign <out> = <in>;` 직결. 없는 포트·`output` 참조·폭 불일치는
    `[Excel 파일 수정]` 3단 오류로 차단한다.
  - 상수(`0`, `1`, `42`, `0xFF`, `8'hA5`, `4'b1010` 등) → `assign <out> = <값>;`(출력 폭에 맞는
    Verilog-2001 리터럴로 정규화, 예: `8'hFF`·`4'hA`). 형식 오류·선언 폭/값 초과는 차단한다.
  - 빈칸 → 포트명이 `PREADY`/`pready`(대소문자 무시)면 `1'b1`, 그 외 output은 `1'b0` 또는
    `{W{1'b0}}`로 0을 채운다.
  - `input` 행에 `Bypass` 값이 적혀 있으면 `[Excel 파일 수정]` 오류로 안내한다.
- 출력은 원본과 같은 파라미터·포트 선언/순서를 유지한 순수 Verilog-2001 `<모듈명>_bypass.v`다.
  Excel 입력은 Bit Depth 폭 식의 파라미터를 기본값 8로 선언한다.
- `[템플릿 다운로드]`: 빈 6열 양식 또는 현재 연 `.xlsx`의 포트가 채워진 6열 `Bypass`
  템플릿 `.xlsx`를 저장한다. 공통 UX(`최근 파일 ▾`, `엑셀이 바뀌면 자동 다시 읽기`,
  `shared/ErrorHint.h` 3단 오류 배지)를 적용했다.

- **저장 전 확인 줄**: 파일 저장 전에 총 포트(입력·출력), 바이패스 규칙(직결·PREADY=1·상수·기본 0 대체), 경고·오류 건수를 요약하고, 오류는 3단 배지 카드(`원인:`·`해결:`)로 보여 준다.

### Memory Wrapper Generator 요약

- ① Excel(`.xlsx`) 열기(또는 `[템플릿 다운로드]`) → ② 메모리 요약 카드(종류 ·
  Depth×Width · Addr Width · IP 모듈명 · 모드 · 초기값 + Signal→Role 매핑 칩) →
  ③ 미리보기 탭(`Verilog (.v)` / `TCL (.tcl)` / ROM이면 `COE (.coe)`·`HEX (.hex)`) →
  ④ `[래퍼 + TCL + 초기값 저장]`을 한 화면에 보여 준다.
- 입력 Excel은 두 시트다.
  - `Memory Config`(`Setting | Value | Notes`): `Module Name`, `Memory Type`
    (`SRAM_1P`·`SRAM_2P`·`ROM`·`SDRAM`·`DRAM`), `Depth`(2~1,048,576), `Width`(1~1024),
    `Addr Width`(비우거나 `auto`면 Depth에서 자동 계산, 다른 값을 적으면 불일치 오류),
    `Init File`(ROM 전용 `.hex`/`.coe`), `IP Module Name`(기본 `blk_mem_gen`),
    `Mode Options`(`READ_FIRST`·`WRITE_FIRST`·`NO_CHANGE`).
  - `Ports`(`Direction | Bit Depth | Signal Name | Role/IP Port`): Signal Name이 래퍼
    포트 이름, Role/IP Port가 Xilinx IP 포트(또는 SDRAM/DRAM 컨트롤러 인터페이스) 이름이다.
    빈 Role은 표 순서대로 자동 매핑한다(예: SRAM_1P `clka, ena, wea, addra, dina, douta`).
- `[템플릿 다운로드]`는 SRAM_1P 예시가 채워진 `Memory Config`·`Ports`와 5종
  (`SRAM_1P`/`SRAM_2P`/`ROM`/`SDRAM`/`DRAM`) 예시·기본 포트 목록이 든 `Examples` 시트를
  함께 저장한다.
- 출력 파일:
  1. `<모듈명>.v` — 순수 Verilog-2001. `` `ifdef FPGA_MEM `` 이면 Excel의 IP 모듈명(기본
     `blk_mem_gen` / SDRAM·DRAM은 MIG·AXI 컨트롤러)을 포트 매핑대로 인스턴스화하고,
     `` `else `` 이면 지정한 Verilog 포트 이름으로 동작하는 행동 모델이다.
     `SRAM_1P`·`SRAM_2P`는 배열 + 동기 읽기/쓰기(`READ_FIRST`/`WRITE_FIRST`/`NO_CHANGE` 반영),
     `ROM`은 `$readmemh("<모듈명>.hex", mem)`, `SDRAM`/`DRAM`은 컨트롤러 인터페이스
     스켈레톤과 명확한 주석이다.
  2. `create_<모듈명>_ip.tcl` — Vivado Tcl Console에서 `source` 한 줄로
     `create_ip -name blk_mem_gen` + `set_property -dict [list CONFIG.Memory_Type … ]` +
     `generate_target all`까지 실행되어 `.xci`가 만들어지는 스크립트다. ROM은
     `CONFIG.Load_Init_File {true} CONFIG.Coe_File {<모듈명>.coe}`를 넣고, SDRAM/DRAM은
     MIG/AXI 컨트롤러 구성 단계·예시 명령을 주석으로 안내한다.
  3. ROM 초기값 `.hex` ↔ `.coe` 양방향 자동 변환 — `.hex`를 넣으면 `.coe`
     (`memory_initialization_radix=16; memory_initialization_vector=...;`)를, `.coe`를
     넣으면 `.hex`를 함께 만든다. `[.hex ↔ .coe 변환]` 버튼으로 파일 하나만 골라 반대
     형식으로 바로 변환할 수도 있다.
- 오류는 모두 `[Excel 파일 수정]` 3단(`원인:` + `해결:`)으로 차단한다: 잘못된 메모리 종류,
  Depth/Width 범위, 빈 모듈명, Addr Width 불일치, 알 수 없는 설정/모드 옵션, 없는 IP 포트
  매핑, 필수 Role 누락, Role 중복, 방향 불일치, 폭 불일치, ROM 초기값 개수·16진수·Width 초과.
- 공통 UX(`최근 파일 ▾`, `엑셀이 바뀌면 자동 다시 읽기`, 3단 오류 배지)와 드래그 앤 드롭을
  적용했다.

- **저장 전 확인 줄**: 파일 저장 전에 총 포트(입력·출력), 생성 파일 종류, 경고·오류 건수를 요약하고, 오류는 3단 배지 카드(`원인:`·`해결:`)로 보여 준다.

### Hierarchy Extractor 요약

- 입력은 **RTL 폴더**(드래그 앤 드롭 또는 `[폴더 열기]`), **`.f` filelist**(`[.f 열기]`, `+incdir+`·`-D`·중첩 `-f`/`-F`·주석·따옴표 경로 지원),
  **여러 `.v`/`.sv` 파일**(`[파일 선택]`, 다중 선택)이다. 헤더(`.vh`/`.svh`)가 있는 모든 폴더는 자동 `+incdir+`로 등록한다.
- 엔진은 **내장 slang v9.0**(별도 verilator/iverilog 불필요)이고, 다른 모듈에서 인스턴스화되지 않은 모듈을
  **Top 후보**로 자동 탐색한다(1개면 자동 선택, 2개 이상이면 옵션 줄의 `Top` 선택기에서 고른다).
- **비동기 로딩 + 진행 표시**: 큰 폴더도 UI를 막지 않고 백그라운드 스레드에서 읽는다. 페이지 위 진행 배너에
  단계(`폴더 스캔 중…` → `Verilog 파싱 중…` → `계층·연결 인덱스 생성 중…`) · 찾은 파일/모듈/인스턴스 수 · 경과 초(`0.0s`) ·
  LG 레드 진행 바 · `[취소]`가 실시간으로 갱신되고, 완료되면 `완료 · N개 파일 · M개 모듈 · X.Xs` 배지가 남는다.
  로딩 중 다른 도구로 옮겨도 사이드바 해당 메뉴 옆에 점·진행 퍼센트가 보이고, 완료되면 클릭해 이동할 수 있는
  토스트(`Hierarchy 로드 완료 · N개 모듈 · X.Xs`)가 뜬다. 취소하면 이전 결과를 그대로 유지한다.
- **Hierarchy는 계층만 먼저 뽑는다**: 무거운 포트 연결·넷 그래프는 Hierarchy Extractor에서 생략하고,
  Signal Tracer가 같은 폴더의 캐시를 요청할 때만 백그라운드로 만든다(대형 설계에서 계층 표시까지 5~7배 빠름).
  Signal Tracer가 먼저 연 폴더는 Hierarchy Extractor가 재파싱 없이 물려받는다.
- **Top 후보 정렬·필터 팝업**: 후보가 50개 이상이어도 안전하도록 `모듈명 (하위 N)` 형식으로
  하위 인스턴스 수 내림차순 → 이름 오름차순 정렬하고, `tb_*`·`*_tb`·단독(하위 0) 모듈 숨기기 토글(기본 켜짐,
  모두 숨겨지면 자동 해제)과 검색 입력이 있는 높이 제한(≤320) 스크롤 팝업에서 고른다.
- 옵션 줄: `Top` 선택 · `제외 패턴`(`tb/, sim/, *_bak.v` 등 글롭/폴더명) · `-D 매크로`(`FPGA_MEM, WIDTH=8`) · `[다시 추출]`.
- 결과 화면: 요약 칩(`Top` · 인스턴스 · 최대 깊이 · 정의 모듈 · 오류/경고 · 미연결 파일 · 소요 ms) +
  3단 오류 배지 패널(`[Verilog 코드 수정]` 파일:줄:열 (코드) · 원인 · 해결, 문법 오류가 있어도 읽히는 부분까지 계속 추출) +
  미리보기 탭(`트리 보기` · `요약·점검` · `미연결 파일` · `문법 검사`).
- **트리 보기 탐색기 UX** (재파싱 없이 즉시, 0ms):
  - **`표시 깊이`(Max Depth)**: `전체` / `1` / `2` / `3` / `4` / `5`(실제 `maxDepth`가 5보다 깊으면 그 범위까지) 버튼.
    누르면 해당 레벨까지 **일괄 펼치기/접기**가 적용되고 `표시 N / 전체 M 노드` 카운트가 함께 갱신된다.
  - **폴더형 개별 펼침/접기**: 각 부모 노드 앞 **`▾`(펼침) / `▸`(접힘)** 클릭(또는 행 클릭)으로 개별 토글,
    잎 노드는 `•`, 접힌 부모에는 **`(하위 N)`** 배지. 깊이 버튼으로 접은 뒤 궁금한 모듈만 `▸`로 더 깊이 열 수 있다.
  - **실시간 검색창**(`모듈명·인스턴스명·파일명 검색…`): 입력하면 일치 노드 + 그 부모 경로만 자동 펼쳐 보여 주고,
    일치 노드는 LG 레드 tint/볼드로 하이라이트, `검색 일치 N건` 카운트 표시. `×`(또는 비우기)로 원래 접힘 상태를 복원한다.
- 내보내기 버튼 4종:
  1. **`[Excel 저장 (4시트)]`** — `전체 계층 표`(8열 `Depth | Full Hierarchy Path | Module Name | Instance Name | Parent | Source File | 포트 수 | 하위 수`,
     블랙박스는 `(미정의/블랙박스)`) · `트리 보기` · `요약·점검`(모듈별 인스턴스 횟수, 미정의/미사용/중복 정의 모듈, 문법 오류·경고) ·
     `미연결 파일`(Top에서 쓰이지 않은 `.v`/`.sv`/`.vh`/`.svh` + 포함 모듈명·추정 사유(미사용/제외됨/중복/파싱 오류)·크기·수정 시각).
     **`표시 깊이`가 `전체`가 아니면** 계층 표·트리 시트만 그 깊이까지 자르고 시트 이름에 `(깊이 ≤ N)`을 붙이며,
     `요약·점검` 시트 맨 윗줄에 `표시 깊이` 행을 남긴다(`요약·점검`·`미연결 파일` 데이터 자체는 항상 전체 기준).
  2. **`[트리 .txt 저장]`** — 들여쓰기 계층 트리 텍스트. `표시 깊이`가 `전체`가 아니면 해당 깊이까지만 내보내고
     첫 줄에 `# 표시 깊이 ≤ N (표시 X / 전체 M 노드)` 머리글을 붙인다.
  3. **`[사용 파일만 .f 저장]`** — 선택 Top 계층이 실제로 쓰는 소스만 담은 `.f` + 사용된 헤더 폴더의 `+incdir+`
  4. **`[폴더 전체 문법 검사 → .txt]`** — **미연결 파일까지 포함한 폴더 전체 `.v`/`.sv`**를 slang으로 검사해
     요약(검사 파일 수 · 에러 · 경고 · 소요 ms) / `[ERROR]`·`[WARN]` 상세(파일:줄:열 + 원인·해결) / 정상 파일 / 미정의·블랙박스 참고를 담은 `.txt` 저장
- **Signal Tracer 캐시 공유**: 추출 결과(계층 노드 + 포트 연결·넷·assign 별칭 그래프)를 `hier_backend` 메모리에 유지해
  `Signal Tracer`가 **재파싱 없이** 즉시 가져다 쓴다(`hierExtractor.cacheSerial`).

### Signal Tracer 요약

- ① **그래프 준비**: `Hierarchy Extractor`에서 이미 폴더를 열었다면 `[Hierarchy 캐시 사용]` 한 번(또는 탭을 열면 자동 연동)으로
  **재파싱 0회**로 즉시 시작한다. `[폴더 열기]`로 직접 열어도 된다(내부적으로 같은 `hier_core` 사용).
- ② **신호명 검색(비트 슬라이스 포함)**: 입력하면서 자동완성 후보 칩을 보여 주고(최대 12개), `irq_pending`, `irq_pending[3:0]`, `rst_n`처럼 검색해 추적한다.
- ③ **실시간 4:3 미리보기**: LG 스타일(화이트 + `#A50034` 레드 + 연회색 카드) 연결도 — Driver(파랑) → 경유 wire 알약 → Load(초록)/비트 슬라이스(앰버)/Top Output(레드 점선) —
  와 하단 요약표(`구분 | 인스턴스 / 계층 | 포트명 (슬라이스) | 파일 : 줄 | 비고`)를 화면에 바로 보여 준다.
  경고(`Driver 0건 — 구동원 미검출`, `Driver N건 — 다중 구동 의심`, `Load 0건 — 소비처 없음`, `신호를 찾지 못함`)는 앰버 줄로 표시한다.
- ④ **복사/저장 버튼 3종**:
  - **`[PPT 도형 복사]`(SVG)** — `image/svg+xml` + 텍스트로 벡터 SVG를 클립보드에 복사 → PowerPoint에서 붙여넣기(Ctrl+V) 후 **`도형으로 변환`**을 누르면 개별 도형으로 편집
  - **`[이미지 복사]`(PNG)** — 1920×1440 PNG를 클립보드에 복사(메신저·문서 붙여넣기용, QtSvg로 래스터화)
  - **`[PPTX 저장]`** — 외부 라이브러리 없이 OpenXML ZIP을 직접 만들어 **열자마자 박스·화살표·표가 네이티브 편집 도형**인 4:3 `.pptx`(10×7.5 in) 저장
- 연결 그래프 규칙: 포트 연결 사슬(하위 인스턴스 포트 ↔ 상위 넷)은 하나의 넷 이름으로 정규화(가장 위 계층 이름 사용),
  `assign a = b;`는 경유 wire 별칭으로 따라가며, 통과(pass-through) 경계 포트는 Driver/Load에서 제외한다.

### Top Builder 요약

- 폴더(드래그 앤 드롭 또는 [폴더 열기])의 `su<숫자>_<모듈명>.xlsx`(숫자 오름차순)만 조립한다.
  모듈 타입 `<모듈명>`, 기본 인스턴스명은 엑셀 파일명 stem 그대로 `su<숫자>_<모듈명>`.
  규칙에 맞지 않는 `.xlsx`는 목록에 빨간색 “인식되지 않는 파일명 형식”으로 표시만 하고 제외한다.
- 입력 Excel은 5열 `Direction | Bit Depth | Signal Name | Top Net Name | Top Type`.
  3열 파일(`Top Net Name / Top Type` 없음), 빈칸, `inout`, 동일 네트의 타입·폭 불일치,
  드라이버 0/2개 이상, 한쪽만 연결된 `wire`는 모두 오류 팝업(파일·행·열·원인·조치)으로 차단한다.
  `Ports` 시트가 20,000행 상한을 넘으면 파일 오류로 차단한다.
- `NC`/상수 리터럴(`1'b0`, `16'shFF`, `8'd10_0` 등)은 `Top Type` 빈칸/`nc`/`const` 허용 → `.port ()` / `.port (1'b0)`.
  리터럴은 크기(0 금지)·부호(`s`)·밑별 자릿수(`b`/`o`/`d`/`h`)·밑줄 규칙(첫 자리 불가)을 검증하고
  상수 `$clog2`도 계산한다.
  계산 안 된 파라미터 폭(`WIDTH`, `datawith*2`)은 추정하지 않고 `[WIDTH-1:0]` 원문 그대로 출력하고
  헤더 주석 `// Parameters used: ...`에 나열한다.
- Top 모듈명 입력(기본 `top`) → `.v` 미리보기 → `[.v 저장]`(임시 파일 안전 교체·롤백).
  260자 초과 경로와 CP949로 표현할 수 없는 임시 경로는 명확한 오류로 알린다.
  Top 모듈명이 포트/인스턴스 이름과 충돌하면 필드 아래에 이유를 표시하고 미리보기를 비운다.
- `Top Net Name` / `Top Type`은 사용자가 엑셀에 직접 적은 값만 사용한다(자동 채우기 없음).
  둘 다 빈 행은 `[Excel 파일 수정]` 오류로 `.v` 생성을 차단한다.
- `[블록도 .svg]`: 외부 라이브러리 없이 밝은 카드형 연결 블록도 SVG(문서 삽입용)를 만들고 XML
  특수문자를 이스케이프하며 제어문자(U+0000~001F, FFFE/FFFF)는 공백으로 바꾼다. `[스텁 .v]`: 서브모듈 빈 껍데기 모듈(방향·폭 동일)을 폴더에 저장한다.
- `[제약 초안]`: Top 포트 기준 주석 처리된 SDC/XDC 템플릿(`create_clock`·`set_input_delay`·
  `set_output_delay`, 모든 수치는 `<TODO: ...>` 자리표시자)을 저장한다.
- **다중 인스턴스 · 자동 인스턴스**: 모듈 목록의 각 행에 `×N` · `[+ 복제]` · `[−]` · 인스턴스 이름 입력칸과
  한 줄 설명이 있다. 1개일 때 기본 이름은 엑셀 파일명 stem 그대로 `su<숫자>_<모듈명>`이고,
  2개 이상이면 `su<숫자>_<모듈명>_0`, `_1`, …이다(쉼표로 이름 직접 편집 가능, 빈 칸은 자동 이름).
  - `포트별 자동 번호(_0,_1)` 토글(기본 OFF): 복제 시 공통 clk·rst가 아닌 네트의 Top Net Name에
    `_0`, `_1`, …을 붙인다. `공통 clk·rst 공유` 토글(기본 ON)이면 Signal Name이 클럭/리셋 패턴인
    포트는 접미사 없이 모든 인스턴스가 같은 네트를 공유한다. 끄면 clk·rst도 인스턴스별로 번호가 붙는다.
  - Top Net Name의 `{i}` 플레이스홀더(예: `data_{i}`, `bus_{i}[7:0]`)는 인스턴스 번호(0부터)로
    치환되며 자동 번호보다 우선한다.
  - `Bypass` 토글(기본 OFF): 켜면 `top.v`에서 그 모듈(다중 인스턴스 모두)의 모듈명만
    `<모듈명>_bypass`로 바꿔 인스턴스화하고 줄 끝에 `// bypass` 주석을 붙인다. 인스턴스 이름은
    그대로이며, 작업 `.json`의 `instances[].bypass`로 저장된다. 블록도 `.svg`에도 `bypass`를 표시한다.
  - 인스턴스 이름이 올바른 식별자가 아니거나 다른 인스턴스·Top 모듈명·Top Net Name과 겹치거나
    인스턴스 수가 1~16을 벗어나면 `[설정 확인]` 3단 오류로 생성을 차단한다.
- **비트 슬라이스(부분 버스 연결)**: Top Net Name에 `bus[7:0]`, `bus[15:8]`, `flags[0]` 같은 상수 정수
  슬라이스를 쓸 수 있다(음수·역순 `bus[0:7]`·소수·변수·`{i}` 외 플레이스홀더·65,535 초과 번호는
  `[Excel 파일 수정]` 오류). 슬라이스 폭이 포트 Bit Depth와 다르면 `포트 폭 8비트 vs 슬라이스
  bus[3:0] 4비트 불일치`로 차단하고, 비정수 폭 식(`WIDTH`) 포트는 슬라이스와 함께 쓰지 않는다.
  - Top 레벨 `wire`/`input`/`output` 폭은 사용처를 모두 덮도록 자동 추론한다(예: `bus[7:0]`과
    `bus[15:8]` → `wire [15:0] bus;`, 인스턴스 연결은 `.port (bus[15:8])`).
  - 서로 다른 output이 같은 비트를 겹쳐 구동하면 `드라이버 충돌` 오류, `wire`/`output`의 빠진
    드라이버 비트나 `wire`/`input`의 빠진 로드 비트(한쪽만 연결된 부분 비트)도 오류로 차단한다.
    반대로 한 output 버스 `bus[7:0]`을 여러 input의 다른 슬라이스(`bus[3:0]` · `bus[7:4]`)나
    `output[7:0]` ↔ `input[3:0]`/`input[7:4]` 조합으로 나눠 연결하는 것은 정상 인정된다.
- 클럭/리셋 이름 기반 참고 경고: 같은 인스턴스에 서로 다른 클럭/리셋 네트, clk/rst의 NC·상수·output
  연결을 조립을 막지 않는 경고로 표시한다(합성·정밀 CDC 검사 대체 아님).

- **연결 점검 · 인라인 수정 · `[수정 Excel 저장]`**: 미연결(빈 `Top Net Name`)과 잘못 연결된 행(폭 불일치·드라이버 충돌·타입 오류 등)만 모아 보여 주는 `연결 점검` 패널(`전체`/`미연결`/`연결 오류` 필터, `차단 오류 목록` 버튼)에서 `Top Net Name`/`Top Type`을 고치고 Enter·포커스 아웃·`[적용]`을 누르면 즉시 다시 조립해 미리보기와 건수를 갱신한다. 수정은 저장 전 편집으로만 유지되며 `[수정 Excel 저장]`으로 해당 `su*.xlsx` 원본에 반영한다(같은 폴더에 `.bak` 자동 백업, 다른 행·시트·헤더 보존, 다른 이름/폴더 저장 옵션, 읽기 전용·260자 경로 가드).
- **`저장 전 확인` 탭**: `[Verilog 미리보기]` 옆 탭에서 포트·wire·파라미터·인스턴스·경고·차단 오류·미연결 요약(차단 오류 = 미연결 + 연결 오류), 3단 오류 해결 가이드, 수정될 Excel 행(원래 값 → 수정 값) 미리보기를 파일 저장 없이 확인한다.

### 작업 상태 저장·불러오기

- 사이드바 하단 `[작업 저장]` / `[작업 불러오기]`: Top 폴더·Top 모듈명·Top Builder 인스턴스 설정
  (파일명별 `count` · `names` · `autoNumber` · `shareClockReset` · `bypass`), APB Excel 경로·모듈명·
  시뮬레이션 토글(기본 OFF), Port Extractor 최근 파일 경로를 `.json` 한 파일로 저장·복원한다.
  `instances` 배열이 없는 예전 `.json`은 인스턴스 설정 없음(각 1개)으로 그대로 읽힌다.
  없는 경로나 깨진 JSON은 크래시 없이 명확한 안내 메시지로 처리한다. 작업 파일은 64KB 상한이며
  NUL·제어문자·양방향 제어문자(RLO 등)가 든 값은 거부한다.

## 저장소 구조

```
verilog-toolbox/
├── CMakeLists.txt          # 단일 진입점: 의존성 1회 로드 + shared + tools/* + shell
├── CMakePresets.json       # msvc-release/debug, linux-gcc-release/debug
├── README.md / README_BUILD.md / SECURITY.md / LICENSE
├── deps/VERSIONS.md        # slang v9.0, libxlsxwriter v1.2.2, OpenXLSX v0.3.2, GoogleTest v1.15.2
├── shell/                  # 통합 셸: main.cpp, ToolRegistry, WorkspaceController,
│                           #   qml/(Main, Sidebar, SidebarItem, MoveButton, ToolHost, Theme,
│                           #        WorkspaceBar, WorkspaceButton)
├── shared/                 # 공통 STATIC 라이브러리(toolbox_shared): ToolboxMeta, WorkspaceState,
│                           #   ErrorHint(3단 오류 배지), RecentFilesStore, FileWatchGuard
├── tools/
│   ├── port_extractor/     # core/ (vpe_core), ui/ (vpe_backend + QML 모듈 VpeUi),
│   │                       # cli/ (vpe_cli → port_extract), tests/ (vpe_tests)
│   ├── apb_reg_generator/  # core/ (apb_core), ui/ (apb_backend + QML 모듈 ApbUi), tests/ (apb_tests),
│   │                       # tb/apb_bit_tb.v (비트 단위 APB4 write/read 테스트벤치)
│   └── top_builder/        # core/ (top_core), ui/ (top_backend + QML 모듈 TopUi), tests/ (top_tests)
│   ├── tb_generator/       # core/ (tb_core: vpe_core 재사용 .v·xlsx 파서, TB Generator),
│   │                       #   ui/ (tb_backend + QML 모듈 TbUi), tests/ (tb_tests)
│   ├── bypass_builder/     # core/ (bypass_core: 5/6열 .xlsx 파서, 규칙 검증, 생성기,
│   │                       #   템플릿 저장), ui/ (bypass_backend + QML 모듈 BypassUi), tests/ (bypass_tests)
│   ├── mem_wrapper/        # core/ (mem_core: 메모리 Excel 검증, .v/.tcl 생성, .hex↔.coe 변환,
│   │                       #   템플릿 저장), ui/ (mem_backend + QML 모듈 MemUi), tests/ (mem_tests)
│   ├── hierarchy_extractor/ # core/ (hier_core: slang 스캔·계층·문법 검사·연결 그래프·4시트 xlsx),
│   │                       #   ui/ (hier_backend + QML 모듈 HierUi), tests/ (hier_tests)
│   └── signal_tracer/      # core/ (st_core: 추적기 + LG 4:3 SVG/PPTX 엔진 + hier 캐시 어댑터),
│                           #   ui/ (st_backend + QML 모듈 StUi), tests/ (st_tests)
├── docs/                   # ADD_NEW_TOOL.md, 사용자 매뉴얼·컨셉·가이드 PDF 3종
└── scripts/                # verify_code_rules.py, run_verilog_lint.py, run_apb_bit_tb.py
```

### 타깃·모듈 이름 (충돌 방지 규칙)

| 종류 | Port Extractor | APB Reg Generator | Top Builder | TB Generator | Bypass Module Builder | Memory Wrapper Generator | Hierarchy Extractor | Signal Tracer | 셸 |
|---|---|---|---|---|---|---|---|---|---|
| 코어 라이브러리 | `vpe_core` (`vpe`) | `apb_core` (`apb`) | `top_core` (`top`) | `tb_core` (`tb`) | `bypass_core` (`bypass`) | `mem_core` (`mem`) | `hier_core` (`hv`) | `st_core` (`sig`) | — |
| 백엔드 라이브러리 | `vpe_backend` | `apb_backend` | `top_backend` | `tb_backend` | `bypass_backend` | `mem_backend` | `hier_backend` | `st_backend` | — |
| QML 모듈 URI | `VpeUi` | `ApbUi` | `TopUi` | `TbUi` | `BypassUi` | `MemUi` | `HierUi` | `StUi` | `ToolboxShell` |
| QML 플러그인 타깃 | `vpe_uiplugin` | `apb_uiplugin` | `top_uiplugin` | `tb_uiplugin` | `bypass_uiplugin` | `mem_uiplugin` | `hier_uiplugin` | `st_uiplugin` | (실행 파일 모듈) |
| Context property | `portExtractor` | `apbReg` | `topBuilder` | `tbController` | `bypassBuilder` | `memWrapper` | `hierExtractor` | `signalTracer` | `toolRegistry`, `toolboxMeta` |
| 실행 파일 | `vpe_cli` → `port_extract` | — | — | — | — | — | — | — | `verilog_toolbox` |
| 테스트 | `vpe_tests` | `apb_tests` | `top_tests` | `tb_tests` | `bypass_tests` | `mem_tests` | `hier_tests` | `st_tests` | — |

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
- 의존성은 인터넷 PC에서 받아 `third_party/`에 반입한다(**의존성 반입 후 오프라인** 빌드).
  slang 전이 의존성 fmt 11.2.0·mimalloc v2.2.3도 함께 반입해야 한다(deps/VERSIONS.md 전이 의존성 절).
  세부 절차는 [README_BUILD.md](README_BUILD.md), 버전표는 [deps/VERSIONS.md](deps/VERSIONS.md).
- 실행 파일: `build\msvc-release\shell\Release\verilog_toolbox.exe`(Windows는 GUI 하위 시스템이라 콘솔 창이 뜨지 않는다),
  CLI는 `build\msvc-release\tools\port_extractor\cli\Release\port_extract.exe`.
- Windows 포터블 zip은 최상위에 초경량 GUI 런처 `verilog_toolbox.exe`(자기 위치의 `app\verilog_toolbox_app.exe`를 실행)만 두고,
  실제 앱(`verilog_toolbox_app.exe`)·`port_extract.exe`·`vc_redist.x64.exe`·Qt DLL/QML은 `app\` 아래에 모은다.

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

파일당 90줄 이하·80칸 이하·`if` 중첩 0·expected JSON(26개)·fixture 짝·CMake 소스
등록 일치·폴더 구조·금지 네트워크 토큰 0·`.gitignore`의
`/core` 규칙·`.gitattributes` PDF binary·QML 모듈 URI/컨텍스트/타깃 이름 충돌 0·
정적 QML 플러그인 링크·`RESOURCE_PREFIX /qt/qml`·Theme 속성/싱글턴·ToolHost `Loader.Error`
처리·QML 레이아웃 import·C++ 인용 `#include` 경로 해석·CMake 타깃 링크 그래프·도구 간
전역 심볼 충돌 0·창 루트 QML 단일성을 검사하고 모두 통과하면 `PASS`(exit 0)로 끝난다.

## CI

`.github/workflows/`에 GitHub Actions 워크플로 두 개가 있다(앱 토큰에 `workflows` 권한이
없어 워크플로 변경은 GitHub 웹에서 직접 커밋한다). 정적 검사 스크립트는 의존성 없이
어디서나 돈다.

- `windows-build.yml` — `ubuntu-latest` 정적 검사(`verify_code_rules.py`) + `windows-2022`
  MSVC 2022/Qt 6.8.0 Release 빌드·`ctest`(vpe/apb/top/tb/bypass/mem/hier/st_tests 8개)·`windeployqt`(QML 9개 모듈)
  ·포터블 패키지(`VerilogToolbox-win64` 아티팩트, 최상위 `verilog_toolbox.exe` 런처 + `app\` 폴더).
- `verilog-lint.yml` — Ubuntu GCC 13 빌드로 `hier_tests`·`st_tests`(slang v9.0 클론 빌드)도 빌드·실행하고,
  `LintDump.*` 테스트가 생성한 APB/Top/TB/Bypass/Mem
  Verilog를 `iverilog`·`verilator`로 린트하고(Top은 다중 인스턴스·비트 슬라이스·Bypass 토글
  시나리오 포함, Bypass는 `<모듈명>_bypass.v`과 bypass로 대체된 `top.v`, Mem은 5종 래퍼의
  `` `else `` 경로와 `FPGA_MEM` + 스텁 IP 경로),
  `python3 scripts/run_apb_bit_tb.py lint-dump/apb`로
  비트 단위 write/read 시뮬레이션(walking-1/0, PSTRB, RO 보호, W1C·RC·비선형 Reset,
  입력 바이트 레인, 출력 포트, 백투백 write→read 코너)을 실행해 `apb-bit-tb-report.md`를
  Step Summary와 `apb-bit-tb-report` 아티팩트로 남긴다.
실행 옵션과 벡터 형식은 [tools/apb_reg_generator/tb/README.md](tools/apb_reg_generator/tb/README.md).

## 라이선스·보안

- 라이선스: [LICENSE](LICENSE) (MIT). 서드파티 라이선스는 [deps/VERSIONS.md](deps/VERSIONS.md).
- 보안 원칙과 취약점 제보: [SECURITY.md](SECURITY.md).
