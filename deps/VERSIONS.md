# 의존성 버전 고정 표 (verilog-toolbox)

통합 앱의 모든 도구가 **같은 의존성을 루트 `CMakeLists.txt`에서 한 번만** 로드한다
(`TOOLBOX_DEPS_DIR`, 기본 `third_party/`). 빌드 중 다운로드는 금지하며, 인터넷이 되는
PC에서 아래 태그로 받아 `third_party/`에 복사해 반입한다.
**오프라인 재현성 원칙**: 태그만 적지 말고 실제 반입한 커밋 SHA와 SHA-256, 반입일,
반입자, 실제 빌드에 쓴 Qt/MSVC 버전을 기록란에 남긴다. 확인하지 않은 SHA는 추측하지
말고 `반입 시 기입`으로 둔다.

| 라이브러리 | 쓰는 도구 | 용도 | 고정 버전(권장) | 라이선스 | 반입 위치 / CMake 타깃 |
|---|---|---|---|---|---|
| slang | Port Extractor | Verilog 파서 (C++ 라이브러리) | **v9.0** (태그 `v9.0`) | MIT | `third_party/slang`, target `slang::slang` 또는 `slang` |
| libxlsxwriter | Port Extractor · APB Reg Generator | Excel 쓰기 | **v1.2.2** (ZLIB 1.2.8+ 필요) | BSD-2-Clause | `third_party/libxlsxwriter`, target `xlsxwriter` |
| OpenXLSX | Port Extractor · APB · Top Builder | Excel 읽기·비교 | **v0.3.2** | BSD-3-Clause | `third_party/OpenXLSX`, target `OpenXLSX::OpenXLSX` 또는 `OpenXLSX` |
| GoogleTest | 공통(테스트) | 단위/통합 테스트 | **v1.15.2** (태그 확인됨) | BSD-3-Clause | `third_party/googletest`, target `gtest_main` |
| Qt | 통합 셸·GUI·CLI | Core / Quick (+ QuickControls2, QuickDialogs2, Svg) | 6.5 이상 (검증 기준 **6.8.0 LTS**, `msvc2022_64`) | LGPLv3 / 상용 | 설치본, `Qt6_DIR` |
| MSVC / GCC | 전체 | 컴파일러 | MSVC 2022 (VS 17, x64) / Linux GCC 13 | — | `CMakePresets.json` |

> `Qt6::Network`·원격 전송 계층은 쓰지 않는다. GUI는 `Qt6::Core` + `Qt6::Quick`이 필수이고,
> QML import용 `Qt6::QuickControls2`(`QtQuick.Controls`)·`Qt6::QuickDialogs2`
> (`QtQuick.Dialogs`)·Signal Tracer용 `Qt6::Svg`는 있으면 링크한다(보통 Qt 설치본에 포함).

## 도구별 CMake 컴파일 정의

루트가 의존성을 로드하면 `TOOLBOX_HAS_SLANG`, `TOOLBOX_HAS_XLSXWRITER`,
`TOOLBOX_HAS_OPENXLSX`, `TOOLBOX_GTEST_TARGETS`가 정해지고, 각 도구 코어가 자기
컴파일 정의를 붙인다.

| 타깃 | 컴파일 정의 | 의미 |
|---|---|---|
| `vpe_core` | `VPE_HAS_SLANG`, `VPE_HAS_XLSXWRITER`, `VPE_HAS_OPENXLSX` | slang/Excel 실제 어댑터 사용 |
| `apb_core` | `APB_HAS_XLSXWRITER`, `APB_HAS_OPENXLSX` | Excel 실제 어댑터 사용 |
| `top_core` | `TOP_HAS_OPENXLSX` | Excel 실제 어댑터 사용(읽기 전용) |

정의가 없는 어댑터는 스텁으로 빌드된다.

## 반입 기록란 (반입 시 채운다)

| 라이브러리 | 반입 태그/커밋 SHA | SHA-256 | 반입일 | 반입자 | 실제 Qt/MSVC(또는 GCC) 버전 |
|---|---|---|---|---|---|
| slang | 반입 시 기입 (`v9.0` 기준) | 반입 시 기입 | 반입 시 기입 | | 반입 시 기입 |
| libxlsxwriter | 반입 시 기입 (`v1.2.2` 기준) | 반입 시 기입 | 반입 시 기입 | | 반입 시 기입 |
| OpenXLSX | 반입 시 기입 (`v0.3.2` 기준) | 반입 시 기입 | 반입 시 기입 | | 반입 시 기입 |
| GoogleTest | 반입 시 기입 (`v1.15.2` 기준) | 반입 시 기입 | 반입 시 기입 | | 반입 시 기입 |
| Qt | 반입 시 기입 (`6.8.0` 기준) | 반입 시 기입 | 반입 시 기입 | | 반입 시 기입 |

## 전이 의존성 (오프라인 추가 반입 대상)

- **slang v9.0**: CMake 구성 시 FetchContent로 **fmt 11.2.0**과 **mimalloc v2.2.3**을
  내려받는다. 오프라인 PC에서는 두 소스를 미리 받아
  `FETCHCONTENT_SOURCE_DIR_FMT`, `FETCHCONTENT_SOURCE_DIR_MIMALLOC` 등으로 경로를
  지정하거나 `third_party/`에 함께 복사해 둔다.
- **libxlsxwriter v1.2.2**: **ZLIB 1.2.8 이상**이 필요하다. Windows는 별도로 ZLIB를
  반입해야 한다(예: vcpkg `zlib:x64-windows`). Linux는 `zlib1g-dev`.
  CI(`windows-build.yml`)는 zlib **v1.3.1**을 정적 빌드해 `ZLIB_ROOT`로 넘긴다.
- **OpenXLSX v0.3.2**: pugixml / zippy / nowide가 소스에 내장되어 오프라인 반입에
  유리하다. **v0.5.1**은 구성 시 네트워크 fetch가 발생하므로 쓰지 않는다. v0.3.2의
  `XLDocument::open`은 `std::string`(UTF-8)을 받는다.
- **GoogleTest v1.15.2**: 추가 전이 의존성 없음(자체 완결).
- **Qt 6.8.0**: 셸·GUI는 Core/Quick(+Controls2/Dialogs2), CLI(`port_extract`)는 Core만.

## 라이선스 주의

- Qt: LGPL 조건에 맞춰 DLL 동적 링크를 유지하고, Qt 소스 수정분은 공개한다.
- slang은 MIT, libxlsxwriter/OpenXLSX/GoogleTest는 BSD 계열이다.
