#pragma once
#include <QString>
#include <QVector>
#include "types/DemuxTypes.h"

namespace apb_demux {

struct VerifyCase {
  QString name;
  bool ok = false;
  bool skipped = false;
  QString detail;
};

struct VerifyReport {
  bool ok = false;
  int staticPass = 0;
  int dynamicPass = 0;
  int checkCount = 0;  // vvp가 보고한 check 수 합계
  QVector<VerifyCase> cases;
  QString log;
  QString summary() const;
};

// outDir에 결과물(.v/.vh)과 테스트벤치를 쓰고
// 정적(매크로·포트 정합성, iverilog, verilator) + 동적(iverilog+vvp)을 실행.
VerifyReport runFullVerify(const DemuxResult& res, const QString& outDir);

}  // namespace apb_demux
