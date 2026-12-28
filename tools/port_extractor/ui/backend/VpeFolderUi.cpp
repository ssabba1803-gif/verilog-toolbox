#include "backend/VpeFolderController.h"

void VpeFolderController::pushUi() {
  QVariantList entries;
  int rec = 0;
  int ign = 0;
  int sel = 0;
  for (const Item& it : items_) {
    QVariantMap m;
    m["path"] = it.path;
    m["relPath"] = it.relPath;
    m["name"] = it.name;
    m["ext"] = it.ext;
    m["reason"] = it.reason;
    m["recognized"] = it.recognized;
    m["checked"] = it.checked;
    m["status"] = it.status;
    m["statusText"] = it.statusText;
    m["topRole"] = it.topRole;
    m["topBadge"] = it.topBadge;
    m["outputNames"] = it.outputNames;
    entries.append(m);
    if (it.recognized) { ++rec; } else { ++ign; }
    if (it.recognized && it.checked) { ++sel; }
  }
  QVariantMap m;
  m["hasFolder"] = !folder_.isEmpty();
  m["folder"] = folder_;
  m["folderName"] = folderName_;
  m["entries"] = entries;
  m["recognizedCount"] = rec;
  m["ignoredCount"] = ign;
  m["selectedCount"] = sel;
  m["outputDir"] = outputDir_;
  QVariantList opts;
  QVariantMap none;
  none["name"] = "";
  none["label"] = "미사용 (Top 연동 안 함)";
  opts.append(none);
  for (const vpe::FolderTopCandidate& c : topPlan_.candidates) {
    QVariantMap o;
    const QString name = QString::fromStdString(c.moduleName);
    o["name"] = name;
    o["label"] = QString("%1 (하위 %2개)").arg(name).arg(c.childCount);
    opts.append(o);
  }
  m["topOptions"] = opts;
  m["topChoice"] = topChoice_;
  m["topAuto"] = topAuto_;
  m["topModule"] = QString::fromStdString(topPlan_.topModule);
  m["topFile"] = QString::fromStdString(topPlan_.topFile);
  m["topInstanceCount"] = static_cast<int>(topPlan_.instances.size());
  m["topError"] = QString::fromStdString(topPlan_.error);
  m["errorText"] = errorText_;
  m["busy"] = busy_;
  m["done"] = done_;
  m["progressText"] = progressText_;
  m["summaryText"] = summaryText_;
  m["failedText"] = failedText_;
  m["warningText"] = warningText_;
  m["successCount"] = successCount_;
  m["failedCount"] = failedCount_;
  m["selectedIndex"] = pv_.selectedIndex;
  m["preview"] = pv_.preview;
  ui_ = m;
  emit uiChanged();
}
