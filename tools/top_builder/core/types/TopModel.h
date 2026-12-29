#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#include "ToolboxMeta.h"

namespace top {

// 매크로 조건 열(USE_FPGA 등) 한 칸. 값 4상태를 엄격히 구분한다.
//  빈칸 = 기본과 동일(분기 없음), NC = 포트는 있고 연결만 (), 
//  NO_PORT(-/ifndef/ASIC_ONLY/OFF) = 포트 자체 생략, 그 외 = ON 시 그 넷.
struct CondCell {
  QString macro;   // 열 머리글(매크로 이름)
  QString col;     // 엑셀 열 문자(오류 위치 표시용)
  QString raw;     // 셀 원문
  int onKind = 0;  // 1=NC, 2=NO_PORT, 3=넷 이름
  QString onNet;   // onKind==3일 때 ON 연결 넷 이름
  bool valid = false;
};

// Excel Ports 시트의 한 행(5열). 셀 값은 앞뒤 공백을 제거한 상태다.
struct InputRow {
  int excelRow = 0;
  QString direction;  // input | output
  QString bitDepth;   // 정수 또는 파라미터 폭 식(원문 유지)
  QString signal;     // 서브모듈 포트 이름
  QString topNet;     // Top Net Name (NC·상수 리터럴·슬라이스 포함)
  QString topType;    // input | output | wire | nc | const | ""
  // D열 Top Net Name 해석 결과: 슬라이스·{i}를 떼어 낸 기본 이름.
  QString netBase;    // 예: "bus[15:8]" → "bus", "data_{i}" → "data_{i}"
  bool sliced = false;
  int sliceHi = 0;    // sliced일 때만 유효(MSB ≥ LSB ≥ 0)
  int sliceLo = 0;
  bool hasIndexPlaceholder = false;  // netBase에 {i} 포함
  bool valid = false;    // 행 단위 규칙을 모두 통과했는가
  bool isNet = false;    // 일반 네트(연결 규칙 대상)
  bool isNc = false;     // .port ()
  bool isConst = false;  // .port (상수 리터럴)
  bool isBaseAbsent = false;  // Top Net Name이 NO_PORT(-): 기본(OFF) 연결 없음
  bool edited = false;   // 연결 점검 패널에서 아직 저장하지 않은 수정
  bool isConcat = false; // Top Type == concat
  QString checkNote;     // 점검 열(Top 로직 연결 점검 문장)
  QVector<CondCell> conds;  // 비어 있지 않은 매크로 조건 열 칸들
  CondCell cond;         // 검증을 통과한 첫 조건(조건 없으면 macro 빈 값)
};

// Port Extractor "연접 분해" 시트의 한 행.
struct ConcatRow {
  int excelRow = 0;
  QString port;
  QString portBits;   // [15:8]
  QString topNet;     // bb 또는 13'd0
  QString netBits;    // [7:0] (상수면 빈 값)
  QString bitSource;  // 명시 | 선언 | 상수
  QString type;       // wire | reg | const | skip
};

// Port Bits가 비었거나 '분해 불가' 표시인 행. 이 포트는 연접을 만들지 않는다.
inline bool concatRowUndecomposable(const ConcatRow& c) {
  if (c.portBits.trimmed().isEmpty()) { return true; }
  return c.portBits == QString::fromUtf8(toolbox::kConcatUndecomposable);
}

// su<숫자>_<모듈명>.xlsx 파일 하나에서 읽은 모듈 정보.
// 인스턴스로 펼쳐질 때는 instanceId(고유 순번)·instanceIndex(0부터)·
// instanceCount(같은 파일의 총 인스턴스 수)가 함께 채워진다.
struct ModuleSource {
  int index = 0;
  QString moduleName;
  QString instanceName;
  int instanceId = 0;     // 0이면 아직 펼쳐지지 않음(수동 구성 테스트)
  int instanceIndex = 0;  // 같은 파일 안에서 몇 번째 인스턴스인가
  int instanceCount = 1;  // 같은 파일에서 만든 인스턴스 수
  QString fileName;
  QString filePath;
  QVector<InputRow> rows;
  QVector<ConcatRow> concatRows;
  bool hasCheckColumn = false;
};

// 폴더에서 찾은 .xlsx 파일 하나(파일명 규칙 일치 여부 포함).
struct FoundFile {
  QString fileName;
  QString filePath;
  int index = -1;
  QString moduleName;
  QString instanceName;
  bool recognized = false;
};

}  // namespace top
