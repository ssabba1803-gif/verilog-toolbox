#include "sim/TopVerify.h"
#include <QDir>
#include <QRegularExpression>
#include "SimTools.h"
#include "exporter/OutputWriter.h"
#include "generator/TopGen.h"
#include "sim/TbTopGen.h"

namespace apb_demux {
namespace {

const QString kTop = QStringLiteral("apb_demux_top");

VerifyCase topSkipped(const QString& name, const QString& why) {
  VerifyCase c;
  c.name = name;
  c.skipped = true;
  c.detail = why;
  return c;
}

bool topHasWarning(const QString& text) {
  return text.contains(QLatin1String("warning"), Qt::CaseInsensitive) ||
         text.contains(QLatin1String("%Error"), Qt::CaseInsensitive);
}

VerifyCase runTopCase(const QString& name, const QString& program,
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

void addTopStatic(VerifyReport& rep, const QString& name,
                  const QString& tool, const QStringList& args,
                  const QString& outDir, const std::atomic<bool>* cancel) {
  if (tool.isEmpty()) {
    rep.cases.append(topSkipped(name, QStringLiteral("도구 없음")));
    return;
  }
  VerifyCase c = runTopCase(name, tool, args, outDir, cancel);
  if (c.ok && topHasWarning(c.detail)) { c.ok = false; }
  if (c.ok) { rep.staticPass += 1; }
  if (c.cancelled) { rep.cancelled = true; }
  rep.cases.append(c);
}

int topCheckCount(const QString& text) {
  const QRegularExpression re(
      QStringLiteral("RESULT: PASS \\((\\d+) checks\\)"));
  const auto m = re.match(text);
  return m.hasMatch() ? m.captured(1).toInt() : 0;
}

int topExpectedCount(const QString& tbText) {
  int n = 0;
  for (const QString& line : tbText.split(QLatin1Char('\n'))) {
    if (line.trimmed().startsWith(QLatin1String("check_"))) { ++n; }
  }
  return n;
}

void addTopDynamic(VerifyReport& rep, const DemuxResult& res,
                   const QString& outDir, const QString& workDir,
                   const toolbox::SimTools& tools,
                   const std::atomic<bool>* cancel) {
  if (!tools.ok) {
    rep.cases.append(topSkipped(kTop + QStringLiteral(":sim"),
                                QStringLiteral("iverilog/vvp 없음")));
    return;
  }
  const QDir wd(workDir);
  const QString tbText = buildTopTestbench(res);
  const QString tbPath = wd.filePath(topTestbenchFileName());
  QString error;
  if (!writeTextFile(tbPath, tbText, error)) {
    VerifyCase c;
    c.name = kTop + QStringLiteral(":tb");
    c.detail = error;
    rep.cases.append(c);
    return;
  }
  const QString vvp = wd.filePath(kTop + QStringLiteral(".vvp"));
  const QString topPath = QDir(outDir).filePath(topFileName());
  VerifyCase cc = runTopCase(kTop + QStringLiteral(":compile"),
      tools.iverilog,
      {"-g2012", "-Wall", "-I", outDir, "-o", vvp, tbPath, topPath},
      workDir, cancel);
  if (cc.ok && topHasWarning(cc.detail)) { cc.ok = false; }
  rep.cases.append(cc);
  if (cc.cancelled) { rep.cancelled = true; }
  if (cc.cancelled || !cc.ok) { return; }
  VerifyCase cr = runTopCase(kTop + QStringLiteral(":vvp"), tools.vvp, {vvp},
                             workDir, cancel);
  const int checks = topCheckCount(cr.detail);
  cr.ok = cr.ok && checks > 0 && checks == topExpectedCount(tbText) &&
          cr.detail.contains(QLatin1String("RESULT: PASS")) &&
          !cr.detail.contains(QLatin1String("RESULT: FAIL"));
  rep.cases.append(cr);
  if (cr.cancelled) { rep.cancelled = true; }
  if (cr.ok) {
    rep.dynamicPass += 1;
    rep.checkCount += checks;
  }
}

}  // namespace

void appendTopVerify(const DemuxResult& res, const QString& outDir,
                     const QString& workDir, const std::atomic<bool>* cancel,
                     VerifyReport& rep) {
  if (res.topVerilog.isEmpty()) { return; }
  const toolbox::SimTools tools = toolbox::locateSimTools();
  addTopStatic(rep, kTop + QStringLiteral(":iverilog"), tools.iverilog,
      {"-g2001", "-Wall", "-tnull", "-s", kTop, topFileName()}, outDir,
      cancel);
  addTopStatic(rep, kTop + QStringLiteral(":verilator"), tools.verilator,
      {"--lint-only", "-Wall", "-Wno-UNSIGNED", "-Wno-CMPCONST",
       "--top-module", kTop, topFileName()}, outDir, cancel);
  addTopDynamic(rep, res, outDir, workDir, tools, cancel);
}

}  // namespace apb_demux
