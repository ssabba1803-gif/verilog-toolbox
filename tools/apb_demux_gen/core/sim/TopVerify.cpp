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
                      const QStringList& args, const QString& workDir) {
  VerifyCase c;
  c.name = name;
  const toolbox::SimProcResult r =
      toolbox::runSimProcess(program, args, workDir, 120000);
  c.ok = r.started && !r.timedOut && r.ok;
  c.detail = r.output.trimmed();
  return c;
}

void addTopStatic(VerifyReport& rep, const QString& name,
                  const QString& tool, const QStringList& args,
                  const QString& outDir) {
  if (tool.isEmpty()) {
    rep.cases.append(topSkipped(name, QStringLiteral("도구 없음")));
    return;
  }
  VerifyCase c = runTopCase(name, tool, args, outDir);
  if (c.ok && topHasWarning(c.detail)) { c.ok = false; }
  if (c.ok) { rep.staticPass += 1; }
  rep.cases.append(c);
}

int topCheckCount(const QString& text) {
  const QRegularExpression re(
      QStringLiteral("RESULT: PASS \\((\\d+) checks\\)"));
  const auto m = re.match(text);
  return m.hasMatch() ? m.captured(1).toInt() : 0;
}

void addTopDynamic(VerifyReport& rep, const DemuxResult& res,
                   const QString& outDir, const toolbox::SimTools& tools) {
  const QDir dir(outDir);
  if (!tools.ok) {
    rep.cases.append(topSkipped(kTop + QStringLiteral(":sim"),
                                QStringLiteral("iverilog/vvp 없음")));
    return;
  }
  QString error;
  const QString tbPath = dir.filePath(topTestbenchFileName());
  if (!writeTextFile(tbPath, buildTopTestbench(res), error)) {
    VerifyCase c;
    c.name = kTop + QStringLiteral(":tb");
    c.detail = error;
    rep.cases.append(c);
    return;
  }
  const QString vvp = dir.filePath(kTop + QStringLiteral(".vvp"));
  VerifyCase cc = runTopCase(kTop + QStringLiteral(":compile"),
      tools.iverilog, {"-g2012", "-Wall", "-o", vvp, tbPath,
                       dir.filePath(topFileName())}, outDir);
  if (cc.ok && topHasWarning(cc.detail)) { cc.ok = false; }
  rep.cases.append(cc);
  if (!cc.ok) { return; }
  VerifyCase cr = runTopCase(kTop + QStringLiteral(":vvp"), tools.vvp,
                             {vvp}, outDir);
  cr.ok = cr.ok && cr.detail.contains(QLatin1String("RESULT: PASS")) &&
          !cr.detail.contains(QLatin1String("RESULT: FAIL"));
  rep.cases.append(cr);
  if (!cr.ok) { return; }
  rep.dynamicPass += 1;
  rep.checkCount += topCheckCount(cr.detail);
}

}  // namespace

void appendTopVerify(const DemuxResult& res, const QString& outDir,
                     VerifyReport& rep) {
  if (res.topVerilog.isEmpty()) { return; }
  const toolbox::SimTools tools = toolbox::locateSimTools();
  addTopStatic(rep, kTop + QStringLiteral(":iverilog"), tools.iverilog,
      {"-g2001", "-Wall", "-tnull", "-s", kTop, topFileName()}, outDir);
  addTopStatic(rep, kTop + QStringLiteral(":verilator"), tools.verilator,
      {"--lint-only", "-Wall", "-Wno-UNSIGNED", "-Wno-CMPCONST",
       "--top-module", kTop, topFileName()}, outDir);
  addTopDynamic(rep, res, outDir, tools);
}

}  // namespace apb_demux
