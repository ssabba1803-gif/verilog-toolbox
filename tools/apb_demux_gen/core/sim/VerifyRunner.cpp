#include "sim/VerifyRunner.h"
#include <QDir>
#include <QRegularExpression>
#include "SimTools.h"
#include "exporter/OutputWriter.h"
#include "sim/StaticCheck.h"
#include "sim/TbGen.h"
#include "sim/TopVerify.h"

namespace apb_demux {
namespace {

VerifyCase skipped(const QString& name, const QString& why) {
  VerifyCase c;
  c.name = name;
  c.skipped = true;
  c.detail = why;
  return c;
}

VerifyCase runCase(const QString& name, const QString& program,
                   const QStringList& args, const QString& workDir) {
  VerifyCase c;
  c.name = name;
  const toolbox::SimProcResult r =
      toolbox::runSimProcess(program, args, workDir, 120000);
  c.ok = r.started && !r.timedOut && r.ok;
  c.detail = r.output.trimmed();
  return c;
}

int parseCheckCount(const QString& text) {
  const QRegularExpression re(
      QStringLiteral("RESULT: PASS \\((\\d+) checks\\)"));
  const auto m = re.match(text);
  if (!m.hasMatch()) { return 0; }
  return m.captured(1).toInt();
}

bool hasWarningText(const QString& text) {
  return text.contains(QLatin1String("warning"), Qt::CaseInsensitive) ||
         text.contains(QLatin1String("%Error"), Qt::CaseInsensitive);
}

void appendStaticTool(VerifyReport& rep, const QString& name,
                      const QString& tool, const QStringList& args,
                      const QString& outDir, const QString& label) {
  if (tool.isEmpty()) {
    rep.cases.append(skipped(name, label + QStringLiteral(" 없음")));
    return;
  }
  VerifyCase c = runCase(name, tool, args, outDir);
  if (c.ok && hasWarningText(c.detail)) { c.ok = false; }
  if (c.ok) { rep.staticPass += 1; }
  rep.cases.append(c);
}

void appendDynamic(VerifyReport& rep, const ModuleUnit& unit,
                   const QVector<Row>& rows, const QString& outDir,
                   const toolbox::SimTools& tools) {
  const QDir dir(outDir);
  const QString vpath = dir.filePath(unit.fileName);
  if (!tools.ok) {
    rep.cases.append(skipped(unit.moduleName + ":sim",
                             QStringLiteral("iverilog/vvp 없음")));
    return;
  }
  QString error;
  const QString tbPath = dir.filePath(testbenchFileName(unit.subTop));
  if (!writeTextFile(tbPath, buildTestbench(unit, rows), error)) {
    VerifyCase c;
    c.name = unit.moduleName + ":tb";
    c.detail = error;
    rep.cases.append(c);
    return;
  }
  const QString vvp = dir.filePath(unit.moduleName + ".vvp");
  VerifyCase cc = runCase(unit.moduleName + ":compile", tools.iverilog,
      {"-g2012", "-Wall", "-o", vvp, tbPath, vpath}, outDir);
  if (cc.ok && hasWarningText(cc.detail)) { cc.ok = false; }
  rep.cases.append(cc);
  if (!cc.ok) { return; }
  VerifyCase cr = runCase(unit.moduleName + ":vvp", tools.vvp, {vvp},
                          outDir);
  cr.ok = cr.ok && cr.detail.contains(QLatin1String("RESULT: PASS")) &&
          !cr.detail.contains(QLatin1String("RESULT: FAIL"));
  rep.cases.append(cr);
  if (!cr.ok) { return; }
  rep.dynamicPass += 1;
  rep.checkCount += parseCheckCount(cr.detail);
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
  VerifyReport rep;
  QString error;
  QStringList files;
  if (!writeOutputs(res, outDir, files, error)) {
    rep.log = error;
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
    const QString vpath = dir.filePath(unit.fileName);
    appendStaticTool(rep, unit.moduleName + ":iverilog", tools.iverilog,
        {"-g2001", "-Wall", "-tnull", "-s", unit.moduleName, vpath},
        outDir, QStringLiteral("iverilog"));
    appendStaticTool(rep, unit.moduleName + ":verilator", tools.verilator,
        {"--lint-only", "-Wall", "-Wno-UNSIGNED", "-Wno-CMPCONST",
         "--top-module", unit.moduleName, vpath},
        outDir, QStringLiteral("verilator"));
    QVector<Row> rows;
    for (int idx : unit.rowIndexes) { rows.append(res.rows.at(idx)); }
    appendDynamic(rep, unit, rows, outDir, tools);
  }
  appendTopVerify(res, outDir, rep);
  bool anyFail = false;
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
