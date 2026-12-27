# APB Reg Generator 비트 단위 테스트벤치

`LintDump.*` CI 테스트가 덤프한 APB RTL(`lint-dump/apb/*.v`)을 Icarus
Verilog로 실제 시뮬레이션해 **모든 비트를 하나씩** write/read 검증하는
테스트벤치와 벡터 형식입니다.

- `apb_bit_tb.v` — 모듈 공용 APB4 마스터 테스트벤치 (pure Verilog-2001)
- `../../../scripts/run_apb_bit_tb.py` — 벡터 생성 · `iverilog`/`vvp` 실행 ·
  채점 · `apb-bit-tb-report.md` 리포트 생성

## 실행

```bash
# CI(verilog-lint)에서는 LintDump.* 가 lint-dump/apb 로 RTL을 덤프한 뒤 실행
python3 scripts/run_apb_bit_tb.py lint-dump/apb
```

- 콘솔에 모듈별 체크/PASS/FAIL/walking 비트 수 표를 출력
  (현재 `LintDump.*`가 생성하는 APB 모듈 8개 기준 총 1244 체크, 모듈별 109~191)
- `apb-bit-tb-report.md` 생성 (환경변수 `GITHUB_STEP_SUMMARY` 가 있으면
  같은 내용을 Step Summary에도 append)
- 실패가 하나라도 있으면 종료 코드 1
- `IVERILOG`, `VVP` 환경변수로 실행 파일 경로를 바꿀 수 있음

## 컴파일 매크로

| 매크로 | 의미 |
|---|---|
| `TB_DUT=<module>` | DUT 모듈 이름 |
| `TB_IN_CFG16` | `input wire [15:0] cfgA` 연결 (cfg_drv[15:0]) |
| `TB_IN_CFG_SLICE` | `input wire [15:8] cfgA` 연결 (cfg_drv[15:8]) |
| `TB_IN_CFG8` | `input wire [7:0] cfgA` 연결 (cfg_drv[7:0]) |
| `TB_OUT_REV` | `output wire [3:0] rev` 를 포트 관찰값으로 사용 |
| `TB_OUT_SHOWN` | `output wire [7:0] shown` 을 포트 관찰값으로 사용 |

## 벡터 파일 형식

한 줄 = 한 벡터: `idx op addr data strb exp_rdata exp_port` (hex)

| op | 동작 |
|---|---|
| `S` | `PRESETn` low 리셋 펄스 후 `cfgA` 핀을 `data[15:0]` 로 구동 |
| `I` | 리셋 없이 `cfgA` 핀만 `data[15:0]` 로 구동 |
| `W` | APB4 write (SETUP→ENABLE). `PREADY==1 && PSLVERR==0` 확인 |
| `R` | APB4 read (SETUP→ENABLE). `PRDATA`, 출력 포트 핀, `PREADY==1`, `PSLVERR==0` 을 기대값과 비교 |
| `B` | 백투백 write→read (`PSEL` 유지, idle 없음). write `PREADY`/`PSLVERR` 와 read `PRDATA`·포트·`PREADY`·`PSLVERR` 함께 확인 |

`W`/`R`/`B` 벡터마다 `CHECK <idx> PASS|FAIL ...` 줄이 출력되고, 실행기가
벡터 목록의 시나리오 이름과 함께 집계합니다.

## 검증 시나리오 (모듈별 레지스터 맵 기준)

1. `PRESETn` 해제 직후 초기값, dirty 상태에서 리셋 재인가 후 초기값 복귀
2. 쓰기 가능 비트 전체 walking-1 / walking-0 (비트당 write+read)
3. `PSTRB[3:0]` 10조합(0000/0001/0010/0100/1000/0011/1100/0101/1010/1111) set·clear 방향 레인 마스킹
4. RO/미사용 비트 위치 32비트 전체 walking-1 write 무시, `0xFFFFFFFF`/`0x00000000` 보호
5. 미정의 주소 read 0, write 무시, 다른 주소 레지스터 불변
6. `cfgA` 입력 패턴 읽기 + 입력 비트 전체 walking-1 / walking-0 (바이트 레인 조립)
7. `output` 포트 핀 정합성 (walking-1 레지스터 비트별)
8. 코너 케이스: `PSTRB=0000` 쓰기 무시, 비정렬 `PADDR`(워드+1) 읽기 0·쓰기 무시,
   `PSEL` 유지 연속 백투백 write→read (`B` 벡터)
