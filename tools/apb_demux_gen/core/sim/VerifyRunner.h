#pragma once
#include <QString>
#include <QVector>
#include <atomic>
#include "types/DemuxTypes.h"

namespace apb_demux {

struct VerifyCase {
  QString name;
  bool ok = false;
  bool skipped = false;
  bool cancelled = false;
  QString detail;
};

struct VerifyReport {
  bool ok = false;
  bool cancelled = false;
  int staticPass = 0;
  int dynamicPass = 0;
  int checkCount = 0;  // vvp가 보고한 check 수 합계
  QVector<VerifyCase> cases;
  QString log;
  QString summary() const;
};

// outDir에 결과물(.v/.vh)을 쓰고, 테스트벤치·.vvp 작업 파일은
// QTemporaryDir에서 만들어 정적(매크로·포트 정합성, iverilog, verilator) +
// 동적(iverilog+vvp)을 실행한다. cancel이 true가 되면 진행 중 프로세스를
// 멈추고 cancelled=true로 돌려준다.
VerifyReport runFullVerify(const DemuxResult& res, const QString& outDir);
VerifyReport runFullVerifyCancelable(const DemuxResult& res,
                                     const QString& outDir,
                                     const std::atomic<bool>* cancel);

}  // namespace apb_demux
