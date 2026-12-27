#include "backend/StAppController.h"
#include "ErrorHint.h"

void StAppController::openFolder(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  hv::ScanConfig cfg;
  cfg.inputs = {path.toStdString()};
  const hv::HierarchyResult hr = hv::extractHierarchy(cfg);
  if (!hr.ok || hr.selectedTop.empty()) {
    const QString cause = hr.fatalError.empty()
        ? QStringLiteral("Top 후보가 %1개라 Top을 정할 수 없습니다.")
              .arg(static_cast<int>(hr.topCandidates.size()))
        : QString::fromStdString(hr.fatalError);
    failSettings(path, cause,
        QStringLiteral("Hierarchy Extractor에서 Top을 선택한 뒤 다시 여세요."));
    return;
  }
  adoptGraph(sig::graphFromHierarchy(hr), false, path);
}
