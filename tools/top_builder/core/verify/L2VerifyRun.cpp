#include "verify/L2Verify.h"
#include <QTemporaryDir>
#include "io/XlsxPathInternal.h"
#include "verify/L2Internal.h"

namespace top::verify {

L2Result runL2VerifyCancelable(const QString& topName,
                               const BuildResult& excel,
                               const QString& topCode,
                               const toolbox::SimTools& tools,
                               const std::atomic<bool>* cancel,
                               int timeoutMs) {
  L2Result res = generateL2Tb(topName, excel, topCode);
  if (!res.emitted) { return res; }
  const bool stop = cancel != nullptr && cancel->load();
  if (stop) {
    res.cancelled = true;
    res.statusText = QStringLiteral("CANCELLED");
    return res;
  }
  if (res.widthUnresolved) {
    res.skipped = true;
    res.statusText = QStringLiteral("SKIP (unresolved width)");
    res.log = "파라미터 폭을 확정할 수 없어 L2를 실행하지 않았습니다: " +
        res.unresolvedNotes.join(", ");
    return res;
  }
  if (!tools.ok) {
    res.skipped = true;
    res.statusText = QStringLiteral("SKIP (simulator not installed)");
    res.log = toolbox::missingToolsMessage();
    return res;
  }
  res.ran = true;
  QTemporaryDir dir(pathdetail::tempDirTemplate("top_l2"));
  if (!dir.isValid()) {
    res.ran = false;
    res.errorText = "임시 폴더를 만들 수 없어 L2를 실행할 수 없습니다.";
    res.statusText = QStringLiteral("FAIL (temp dir)");
    return res;
  }
  const QString topPath = dir.filePath("top.v");
  const QString tbPath = dir.filePath(res.tbFileName);
  const QString simPath = dir.filePath("l2_sim.out");
  const bool wrote = l2detail::writeTextFile(topPath, topCode) &&
      l2detail::writeTextFile(tbPath, res.tbText);
  if (!wrote) {
    res.ran = false;
    res.errorText = "임시 폴더에 L2 파일을 쓰지 못했습니다.";
    res.statusText = QStringLiteral("FAIL (write)");
    return res;
  }
  return l2detail::runL2FromTemp(res, topPath, tbPath, simPath, dir.path(),
                                 tools, timeoutMs, cancel);
}

L2Result runL2VerifyWithTools(const QString& topName,
                              const BuildResult& excel,
                              const QString& topCode,
                              const toolbox::SimTools& tools,
                              int timeoutMs) {
  return runL2VerifyCancelable(topName, excel, topCode, tools, nullptr,
                               timeoutMs);
}

L2Result runL2Verify(const QString& topName, const BuildResult& excel,
                     const QString& topCode, int timeoutMs) {
  return runL2VerifyCancelable(topName, excel, topCode,
                               toolbox::locateSimTools(), nullptr, timeoutMs);
}

}  // namespace top::verify
