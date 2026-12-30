#include <QFileInfo>
#include "ErrorHint.h"
#include "builder/TopBuildFromFiles.h"
#include "builder/TopBuilder.h"
#include "verify/L2Verify.h"
#include "verify/TopBuildCli.h"
#include "verify/Verify.h"
namespace top::verify {

TopBuildRun runTopBuild(const TopBuildOptions& opt) {
  using namespace clidetail;
  TopBuildRun out;
  out.exitCode = 2;
  if (opt.excel.isEmpty()) {
    out.output = "오류: --excel <폴더|파일>이 필요합니다.\n";
    return out;
  }
  for (const QString& p : opt.excel) {
    if (QFileInfo::exists(p)) { continue; }
    out.output = "오류: " + toolbox::formatError(
        toolbox::ErrorTarget::Environment, QFileInfo(p).fileName(),
        QStringLiteral("엑셀 폴더/파일을 찾을 수 없습니다(이동/삭제됨)."),
        QStringLiteral("경로를 확인하고 다시 지정하세요.")) + "\n";
    return out;
  }
  const bool hasExt = !opt.externalTop.isEmpty();
  QString extCode;
  const bool extOk = !hasExt || readTextFile(opt.externalTop, extCode);
  if (!extOk) {
    out.output = "오류: 외부 top.v를 읽을 수 없습니다: " +
        opt.externalTop + "\n";
    return out;
  }
  QString topName = opt.topName;
  if (hasExt && topName.isEmpty()) { topName = detectTopModuleName(extCode); }
  if (topName.isEmpty()) { topName = QStringLiteral("top"); }
  const QFileInfo first(opt.excel.first());
  const bool oneDir = opt.excel.size() == 1 && first.isDir();
  BuildResult b = oneDir
      ? top::buildFromFolder(first.absoluteFilePath(), topName)
      : top::buildFromExcelFiles(opt.excel, topName);
  if (!b.ok || !b.errors.isEmpty()) {
    QStringList errs;
    for (const SourceError& e : b.errors) { errs << e.toText(); }
    out.output = "오류: Excel 조립 실패\n" + errs.join("\n") + "\n";
    return out;
  }
  QStringList lines;
  lines << QString("Top 생성: %1 (인스턴스 %2, Top 포트 %3)")
      .arg(topName).arg(b.instanceCount).arg(b.portCount);
  const QString topCode = hasExt ? extCode : b.code;
  QString err;
  const bool writeOut = !opt.outTop.isEmpty() && !hasExt;
  const bool outOk = !writeOut || writeTextFile(opt.outTop, topCode, err);
  if (!outOk) {
    out.output = "오류: top.v 저장 실패: " + err + "\n";
    return out;
  }
  if (writeOut) { lines << "top.v 저장: " + opt.outTop; }
  const bool didL1 = opt.verify || hasExt;
  VerifyResult v;
  bool l1Fail = false;
  if (didL1) {
    v = verifyTopCode(topName, b.modules, b.nets, b.params, topCode);
    lines << l1SummaryLine(v);
    l1Fail = v.hasFail() || (opt.strict && v.manualCount > 0);
  }
  const bool needL2 = opt.sim || !opt.emitL2Tb.isEmpty();
  L2Result l2;
  if (needL2) {
    l2 = opt.sim ? runL2Verify(topName, b, topCode, opt.timeoutMs)
                 : generateL2Tb(topName, b, topCode);
  }
  const bool emitTb = needL2 && !opt.emitL2Tb.isEmpty() && l2.emitted;
  const bool tbOk = !emitTb || writeTextFile(opt.emitL2Tb, l2.tbText, err);
  if (!tbOk) {
    out.output = "오류: L2 TB 저장 실패: " + err + "\n";
    return out;
  }
  if (emitTb) { lines << "L2 TB 저장: " + opt.emitL2Tb; }
  bool l2Fail = false, toolMissing = false;
  if (needL2) {
    toolMissing = opt.sim && l2.skipped && !l2.widthUnresolved;
    // 임시 폴더·파일 쓰기 실패처럼 ran=false여도 건너뜀(skipped)이 아닌
    // 비통과는 모두 실패로 계산한다.
    l2Fail = opt.sim && !l2.skipped && !l2.pass;
    lines << "L2 검증: " + l2.statusText;
  }
  const L2Result* l2Ptr = needL2 ? &l2 : nullptr;
  const bool repOk = handleCliReport(opt.report, didL1, v, l2Ptr, err);
  if (!repOk) {
    out.output = "오류: 보고서 저장 실패: " + err + "\n";
    return out;
  }
  if (!opt.report.isEmpty()) { lines << "보고서 저장: " + opt.report; }
  out.exitCode = (l1Fail || l2Fail) ? 1 : (toolMissing ? 3 : 0);
  out.output = lines.join("\n") + "\n";
  return out;
}
}  // namespace top::verify

namespace top::verify {

TopBuildRun executeTopBuildCli(const QStringList& args) {
  TopBuildRun out;
  const TopBuildOptions opt = parseTopBuildOptions(args);
  if (opt.help) {
    out.exitCode = 0;
    out.output = topBuildUsage();
    return out;
  }
  if (!opt.ok) {
    out.exitCode = 2;
    out.output = "오류: " + opt.error + "\n" + topBuildUsage();
    return out;
  }
  return runTopBuild(opt);
}

}  // namespace top::verify
