#include <QDir>
#include <QFile>
#include <QFileInfo>
#include "backend/TopPipelineInternal.h"
#include "builder/ParallelBuild.h"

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
    return true;
  }
  doneStep(c, 1, "PASS", QString("인스턴스 %1개 · 포트 %2개 · wire %3개")
      .arg(b.instanceCount).arg(b.portCount).arg(b.wireCount));
  return true;
}

}  // namespace toppipe
