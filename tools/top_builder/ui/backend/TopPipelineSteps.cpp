#include <QDir>
#include <QFile>
#include <QFileInfo>
#include "backend/TopPipelineInternal.h"
#include "builder/ParallelBuild.h"
#include "verify/Verify.h"

namespace toppipe {

bool stepLoadExcel(TopPipelineCtx& c) {
  if (isCancelled(c)) { return false; }
  startStep(c, 0);
  if (sleepCancelled(c)) { return false; }
  top::ParallelReadStats st;
  const top::BuildResult b = top::buildFromFolderParallel(
      c.input.folderPath, c.input.topName, c.input.opts, c.input.edits,
      c.cancel.get(), &st);
  if (st.cancelled || isCancelled(c)) { return false; }
  c.out->build = b;
  c.out->fileCount = st.fileCount;
  c.out->threadCount = st.threadCount;
  if (b.files.isEmpty()) {
    doneStep(c, 0, "FAIL", "폴더에 .xlsx 파일 없음");
    skipRemaining(c, 1, "이전 단계 실패");
    return true;
  }
  doneStep(c, 0, "PASS", QString("Excel %1개 · 병렬 %2스레드 · 오류 %3건")
      .arg(st.fileCount).arg(st.threadCount).arg(b.errors.size()));
  if (isCancelled(c)) { return false; }
  startStep(c, 1);
  if (sleepCancelled(c)) { return false; }
  c.out->buildOk = b.ok && b.errors.isEmpty();
  if (!c.out->buildOk) {
    doneStep(c, 1, "FAIL",
             QString("차단 오류 %1건 · Top Verilog 생성 차단")
                 .arg(b.errors.size()));
    skipRemaining(c, 2, "이전 단계 실패");
    return true;
  }
  doneStep(c, 1, "PASS", QString("인스턴스 %1개 · 포트 %2개 · wire %3개")
      .arg(b.instanceCount).arg(b.portCount).arg(b.wireCount));
  return true;
}

bool stepL1(TopPipelineCtx& c) {
  if (isCancelled(c)) { return false; }
  startStep(c, 2);
  if (sleepCancelled(c)) { return false; }
  const top::verify::VerifyResult v =
      top::verify::verifyBuild(c.input.topName, c.out->build);
  if (isCancelled(c)) { return false; }
  c.out->l1 = v;
  c.out->l1Ran = true;
  QString status = QStringLiteral("PASS");
  QString detail = QString("PASS %1비트 · 실패 %2 · 경고 %3")
      .arg(v.passBits).arg(v.failCount).arg(v.warnCount());
  if (!v.fatalError.isEmpty()) {
    status = QStringLiteral("FAIL");
    detail = "L1 오류 · " + v.fatalError;
  } else if (v.hasFail()) {
    status = QStringLiteral("FAIL");
  }
  doneStep(c, 2, status, detail);
  return true;
}

bool stepL2(TopPipelineCtx& c) {
  if (isCancelled(c)) { return false; }
  startStep(c, 3);
  if (sleepCancelled(c)) { return false; }
  const top::verify::L2Result r = top::verify::runL2VerifyCancelable(
      c.input.topName, c.out->build, c.out->build.code, c.tools,
      c.cancel.get(), 60000);
  if (r.cancelled || isCancelled(c)) { return false; }
  c.out->l2 = r;
  c.out->l2Ran = true;
  QString status = QStringLiteral("FAIL");
  QString detail = r.statusText;
  const bool noTool = !c.tools.ok;
  if (r.skipped && noTool) {
    status = QStringLiteral("SKIP");
    detail = "툴 없음 · iverilog/vvp 미설치";
  } else if (r.skipped) {
    status = QStringLiteral("SKIP");
    detail = r.widthUnresolved ? "파라미터 폭 미해결" : r.statusText;
  } else if (r.pass) {
    status = QStringLiteral("PASS");
    detail = QString("PASS %1 · FAIL %2")
        .arg(r.passChecks).arg(r.failChecks);
  }
  doneStep(c, 3, status, detail);
  return true;
}

QString findExternalTop(const QString& folder, const QString& topName) {
  QDir dir(folder);
  QStringList names;
  if (!topName.isEmpty()) { names << topName + ".v"; }
  names << "top.v";
  for (const QString& n : names) {
    const QString path = dir.filePath(n);
    if (QFileInfo(path).isFile()) { return path; }
  }
  return QString();
}

bool stepExternal(TopPipelineCtx& c) {
  if (isCancelled(c)) { return false; }
  startStep(c, 4);
  if (sleepCancelled(c)) { return false; }
  const QString path = findExternalTop(c.input.folderPath, c.input.topName);
  const QString base = c.input.topName.isEmpty() ? QStringLiteral("top")
                                                 : c.input.topName;
  if (path.isEmpty()) {
    doneStep(c, 4, "SKIP", "파일 없음 · " + base + ".v 없음");
    return true;
  }
  QFile in(path);
  if (!in.open(QIODevice::ReadOnly)) {
    doneStep(c, 4, "FAIL", QFileInfo(path).fileName() + " 읽기 실패");
    return true;
  }
  const QString text = QString::fromUtf8(in.readAll());
  in.close();
  QString name = top::verify::detectTopModuleName(text);
  if (name.isEmpty()) { name = c.input.topName; }
  const top::verify::VerifyResult v = top::verify::verifyTopCode(
      name, c.out->build.modules, c.out->build.nets, c.out->build.params,
      text);
  if (isCancelled(c)) { return false; }
  c.out->external = v;
  c.out->externalRan = true;
  c.out->externalName = name;
  c.out->externalFile = QFileInfo(path).fileName();
  QString status = QStringLiteral("PASS");
  QString detail = QString("%1 · PASS %2비트 · 실패 %3")
      .arg(QFileInfo(path).fileName()).arg(v.passBits).arg(v.failCount);
  if (!v.fatalError.isEmpty()) {
    status = QStringLiteral("FAIL");
    detail = QFileInfo(path).fileName() + " · L1 오류 · " + v.fatalError;
  } else if (v.hasFail()) {
    status = QStringLiteral("FAIL");
  }
  doneStep(c, 4, status, detail);
  return true;
}

}  // namespace toppipe
