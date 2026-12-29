#pragma once
#include <QString>
#include <QStringList>
#include "verify/L2Verify.h"
#include "verify/Verify.h"
namespace top::verify {

// top_build CLI 옵션(설계서 §7 + Stage 2 확장).
struct TopBuildOptions {
  bool help = false;
  bool ok = true;
  QString error;
  QStringList excel;      // 폴더 1개 또는 .xlsx 파일 목록
  QString topName;        // 없으면 외부 top.v에서 감지 또는 "top"
  QString outTop;         // --out <top.v>
  bool verify = false;    // --verify (L1)
  QString externalTop;    // --verify-external / --check-top
  QString emitL2Tb;       // --emit-l2-tb <tb.v>
  bool sim = false;       // --sim (L2 실제 실행)
  QString report;         // --report <out.txt|out.csv>
  bool strict = false;    // --strict (MANUAL도 실패)
  int timeoutMs = 60000;
};

struct TopBuildRun {
  int exitCode = 0;  // 0 PASS · 1 FAIL · 2 입력 오류 · 3 도구 없음
  QString output;
};

// args[0]은 프로그램 이름을 제외한 인자 목록이다.
TopBuildOptions parseTopBuildOptions(const QStringList& args);
QString topBuildUsage();
TopBuildRun runTopBuild(const TopBuildOptions& opt);
TopBuildRun executeTopBuildCli(const QStringList& args);

}  // namespace top::verify

namespace top::verify::clidetail {

bool readTextFile(const QString& path, QString& out);
bool writeTextFile(const QString& path, const QString& text, QString& err);
QString l1SummaryLine(const VerifyResult& v);
QString cliReportText(bool csv, bool didL1, const VerifyResult& v,
                      const L2Result* l2);
bool handleCliReport(const QString& reportPath, bool didL1,
                     const VerifyResult& v, const L2Result* l2,
                     QString& err);

}  // namespace top::verify::clidetail
