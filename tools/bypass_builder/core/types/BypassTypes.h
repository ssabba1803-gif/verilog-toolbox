#pragma once
#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>
#include "ErrorHint.h"

namespace bypass {

// Port Extractor 5열 Excel 또는 .v에서 읽은 포트 하나.
struct BypassPort {
  QString direction;   // input | output | inout
  QString bitDepth;    // 원문 (8, WIDTH, ...)
  QString signal;      // 포트 이름
  QString bypassSpec;  // F열 원문 (Excel만, .v는 빈 문자열)
  int excelRow = 0;    // 1-based Excel 행(.v는 0)
  bool widthKnown = false;
  int width = 1;
  QString widthExpr;   // 폭을 확정하지 못했을 때의 식
};

// output 포트 하나에 적용할 바이패스 규칙.
struct Rule {
  enum Kind { Zero, PreadyOne, Direct, Constant };
  Kind kind = Zero;
  QString outName;
  QString source;      // Direct: input 포트 이름
  QString rhs;         // assign 오른쪽 값 (상수 리터럴 등)
  QString assignText;  // "assign out = rhs;"
  int excelRow = 0;
};

// 생성할 모듈의 원본 정의. .v는 원문 헤더(paramText·portText)를 그대로 쓴다.
struct Design {
  QString moduleName;
  QString sourceFile;
  bool fromExcel = false;
  bool rawHeader = false;
  QString paramText;   // #( ... ) 안쪽 (.v 원문)
  QString portText;    // ( ... ) 안쪽 (줄 단위)
  QVector<BypassPort> ports;
  QStringList parameters;              // Excel 폭 식에서 뽑은 파라미터
  QMap<QString, qlonglong> paramValues;  // 폭 계산용 기본값
};

// 사용자에게 보여 줄 3단 오류 한 건.
struct SourceError {
  QString file;
  int row = 0;
  QString column;
  QString cause;
  QString action;
  toolbox::ErrorTarget target = toolbox::ErrorTarget::ExcelFile;
  QString toText() const;
};

// 도구 한 번 실행의 결과 묶음.
struct BypassResult {
  bool ok = false;
  QString code;
  QString moduleName;
  QString outputName;
  Design design;
  QVector<Rule> rules;
  QVector<SourceError> errors;
  int inputCount = 0;
  int outputCount = 0;
  int directCount = 0;
  int preadyCount = 0;
  int zeroCount = 0;
  int constCount = 0;
  QString errorText() const;
};

}  // namespace bypass
