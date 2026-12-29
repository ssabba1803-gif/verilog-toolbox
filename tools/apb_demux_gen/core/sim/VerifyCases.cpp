#include "sim/VerifyCases.h"
#include <QDir>
#include <QRegularExpression>
#include "exporter/OutputWriter.h"
#include "sim/TbGen.h"

namespace apb_demux {
namespace vcases {
namespace {

VerifyCase skipped(const QString& name, const QString& why) {
  VerifyCase c;
  c.name = name;
  c.skipped = true;
  c.detail = why;
  return c;
}

VerifyCase runCase(const QString& name, const QString& program,
                   const QStringList& args, const QString& workDir,
                   const std::atomic<bool>* cancel) {
  VerifyCase c;
  c.name = name;
  const toolbox::SimProcResult r = toolbox::runSimProcessCancelable(
      program, args, workDir, 120000, cancel);
  c.cancelled = r.cancelled;
  c.ok = r.started && !r.timedOut && !r.cancelled && r.ok;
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

int expectedCheckCount(const QString& tbText) {
  int n = 0;
  for (const QString& line : tbText.split(QLatin1Char('\n'))) {
    if (line.trimmed().startsWith(QLatin1String("check_"))) { ++n; }
  }
  return n;
}

bool hasWarningText(const QString& text) {
  return text.contains(QLatin1String("warning"), Qt::CaseInsensitive) ||
         text.contains(QLatin1String("%Error"), Qt::CaseInsensitive);
}

}  // namespace

VerifyCase makeSkipped(const QString& name, const QString& why) {
  return skipped(name, why);
}

void appendStaticTool(VerifyReport& rep, const QString& name,
                      const QString& tool, const QStringList& args,
                      const QString& outDir, const QString& label,
                      const std::atomic<bool>* cancel) {
  if (tool.isEmpty()) {
    rep.cases.append(skipped(name, label + QStringLiteral(" 없음")));
    return;
  }
  VerifyCase c = runCase(name, tool, args, outDir, cancel);
  if (c.ok && hasWarningText(c.detail)) { c.ok = false; }
  if (c.ok) { rep.staticPass += 1; }
  if (c.cancelled) { rep.cancelled = true; }
  rep.cases.append(c);
}

void appendDynamic(VerifyReport& rep, const ModuleUnit& unit,
                   const QVector<Row>& rows, const QString& outDir,
                   const QString& workDir, const toolbox::SimTools& tools,
                   const std::atomic<bool>* cancel) {
  const QDir dir(outDir);
  const QString vpath = dir.filePath(unit.fileName);
  if (!tools.ok) {
    rep.cases.append(skipped(unit.moduleName + ":sim",
                             QStringLiteral("iverilog/vvp 없음")));
    return;
  }
  const QDir wd(workDir);
  const QString tbText = buildTestbench(unit, rows);
  const QString tbPath = wd.filePath(testbenchFileName(unit.subTop));
  QString error;
  if (!writeTextFile(tbPath, tbText, error)) {
    VerifyCase c;
    c.name = unit.moduleName + ":tb";
    c.detail = error;
    rep.cases.append(c);
    return;
  }
  const QString vvp = wd.filePath(unit.moduleName + ".vvp");
  VerifyCase cc = runCase(unit.moduleName + ":compile", tools.iverilog,
      {"-g2012", "-Wall", "-I", outDir, "-o", vvp, tbPath, vpath},
      workDir, cancel);
  if (cc.ok && hasWarningText(cc.detail)) { cc.ok = false; }
  rep.cases.append(cc);
  if (cc.cancelled) { rep.cancelled = true; }
  if (cc.cancelled || !cc.ok) { return; }
  VerifyCase cr = runCase(unit.moduleName + ":vvp", tools.vvp, {vvp},
                          workDir, cancel);
  const int checks = parseCheckCount(cr.detail);
  const int expected = expectedCheckCount(tbText);
  // 검사 0건이거나 기대 검사 수와 다르면 PASS로 인정하지 않는다.
  cr.ok = cr.ok && checks > 0 && checks == expected &&
          cr.detail.contains(QLatin1String("RESULT: PASS")) &&
          !cr.detail.contains(QLatin1String("RESULT: FAIL"));
  rep.cases.append(cr);
  if (cr.cancelled) { rep.cancelled = true; }
  if (cr.ok) {
    rep.dynamicPass += 1;
    rep.checkCount += checks;
  }
}

}  // namespace vcases
}  // namespace apb_demux
