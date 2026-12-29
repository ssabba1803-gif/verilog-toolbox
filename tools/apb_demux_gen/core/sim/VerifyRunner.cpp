#include "sim/VerifyRunner.h"
#include <QDir>
#include <QTemporaryDir>
#include "SimTools.h"
#include "exporter/OutputWriter.h"
#include "sim/StaticCheck.h"
#include "sim/TopVerify.h"
#include "sim/VerifyCases.h"

namespace apb_demux {
namespace {

bool cancelNow(const std::atomic<bool>* cancel) {
  return cancel != nullptr && cancel->load();
}

}  // namespace

QString VerifyReport::summary() const {
  int failed = 0;
  int skippedN = 0;
  for (const VerifyCase& c : cases) {
    if (c.skipped) { skippedN += 1; }
    else if (!c.ok) { failed += 1; }
  }
  return QString("정적 통과 %1 · 동적 통과 %2 · vvp 체크 %3 · 실패 %4 · "
                 "건너뜀 %5")
      .arg(staticPass).arg(dynamicPass).arg(checkCount).arg(failed)
      .arg(skippedN);
}

VerifyReport runFullVerify(const DemuxResult& res, const QString& outDir) {
  return runFullVerifyCancelable(res, outDir, nullptr);
}

VerifyReport runFullVerifyCancelable(const DemuxResult& res,
                                     const QString& outDir,
                                     const std::atomic<bool>* cancel) {
  VerifyReport rep;
  QString error;
  QStringList files;
  if (!writeOutputs(res, outDir, files, error)) {
    rep.log = error;
    return rep;
  }
  QTemporaryDir work(QDir::tempPath() + "/apbdmx_verify_XXXXXX");
  if (!work.isValid()) {
    rep.log = QStringLiteral("임시 작업 폴더를 만들 수 없습니다.");
    return rep;
  }
  const QStringList probs = staticConsistencyProblems(res);
  VerifyCase cons;
  cons.name = QStringLiteral("consistency");
  cons.ok = probs.isEmpty();
  cons.detail = probs.join(QStringLiteral("; "));
  if (cons.ok) { rep.staticPass += 1; }
  rep.cases.append(cons);
  const toolbox::SimTools tools = toolbox::locateSimTools();
  const QDir dir(outDir);
  for (const ModuleUnit& unit : res.modules) {
    if (cancelNow(cancel)) { rep.cancelled = true; break; }
    const QString vpath = dir.filePath(unit.fileName);
    vcases::appendStaticTool(rep, unit.moduleName + ":iverilog",
        tools.iverilog,
        {"-g2001", "-Wall", "-tnull", "-s", unit.moduleName, vpath},
        outDir, QStringLiteral("iverilog"), cancel);
    vcases::appendStaticTool(rep, unit.moduleName + ":verilator",
        tools.verilator,
        {"--lint-only", "-Wall", "-Wno-UNSIGNED", "-Wno-CMPCONST",
         "--top-module", unit.moduleName, vpath},
        outDir, QStringLiteral("verilator"), cancel);
    QVector<Row> rows;
    for (int idx : unit.rowIndexes) { rows.append(res.rows.at(idx)); }
    vcases::appendDynamic(rep, unit, rows, outDir, work.path(), tools,
                          cancel);
  }
  if (!rep.cancelled) {
    appendTopVerify(res, outDir, work.path(), cancel, rep);
  }
  bool anyFail = rep.cancelled;
  for (const VerifyCase& c : rep.cases) {
    if (!c.skipped && !c.ok) { anyFail = true; }
    rep.log += QString("[%1] %2 %3\n")
        .arg(c.skipped ? "SKIP" : (c.ok ? "PASS" : "FAIL"), c.name,
             c.detail);
  }
  rep.ok = !anyFail;
  return rep;
}

}  // namespace apb_demux
