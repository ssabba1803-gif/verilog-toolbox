#pragma once
#include <QString>
#include <QVector>

namespace top {

// Excel Ports 시트의 한 행(5열). 셀 값은 앞뒤 공백을 제거한 상태다.
struct InputRow {
  int excelRow = 0;
  QString direction;  // input | output
  QString bitDepth;   // 정수 또는 파라미터 폭 식(원문 유지)
  QString signal;     // 서브모듈 포트 이름
  QString topNet;     // Top Net Name (NC·상수 리터럴 포함)
  QString topType;    // input | output | wire | nc | const | ""
  bool valid = false;    // 행 단위 규칙을 모두 통과했는가
  bool isNet = false;    // 일반 네트(연결 규칙 대상)
  bool isNc = false;     // .port ()
  bool isConst = false;  // .port (상수 리터럴)
  bool autoFill = false;  // 자동 매칭이 채워 줄 빈 Top Net Name/Type 행
};

// su<숫자>_<모듈명>.xlsx 파일 하나에서 읽은 모듈 정보.
struct ModuleSource {
  int index = 0;
  QString moduleName;
  QString instanceName;
  QString fileName;
  QString filePath;
  QVector<InputRow> rows;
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
