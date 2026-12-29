#pragma once
#include <QString>
#include <QStringList>
#include <QVector>

namespace top::verify {

// L1 정적 왕복 검증 판정 종류(설계서 §2).
enum class Status {
  Pass, Missing, Extra, Bit, Net, Dir, Width, Const, Multi, Undriven,
  Manual, Skip
};

inline constexpr int kStatusCount = 12;

QString statusKey(Status s);
QString statusLabel(Status s);
bool statusIsFail(Status s);
int statusIndex(Status s);

// 보고서·UI 한 줄. 같은 (인스턴스, 포트) 안에서 상태가 같은 비트 구간을
// 하나의 행으로 묶는다.
struct VerifyRow {
  Status status = Status::Pass;
  QString instance;
  QString moduleName;
  QString port;
  QString dir;
  QString kind;       // net | slice | concat | const | nc | top_logic
  QString portBits;   // [7:4] / [3] / ""
  QString expected;
  QString actual;
  QString message;
  QString file;       // Excel 파일명
  int excelRow = 0;
  int topLine = 0;    // top.v 줄 번호
  int bitCount = 0;
};

struct VerifyResult {
  bool ran = false;
  bool ok = false;
  QString topName;
  QString fatalError;
  QStringList diagnostics;
  int instanceCount = 0;
  int checkedBits = 0;
  int passBits = 0;
  int failCount = 0;
  int manualCount = 0;
  int skipCount = 0;
  int elapsedMs = 0;
  int statusRows[kStatusCount] = {};
  QVector<VerifyRow> rows;
  int warnCount() const { return manualCount + skipCount; }
  bool hasFail() const { return failCount > 0 || !fatalError.isEmpty(); }
};

}  // namespace top::verify
