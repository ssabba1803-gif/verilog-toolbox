#include "VpeTopLinkUi.h"
#include <QString>
#include <QVariantList>
#include <cstddef>
#include <string>
#include "../../core/types/TopLinkTypes.h"

namespace {
const vpe::ModuleTopLink* findLink(const vpe::ExtractResult& res,
                                   const QString& module) {
  const std::string name = module.toStdString();
  for (const vpe::ModuleTopLink& l : res.topLinks) {
    if (l.moduleName == name) { return &l; }
  }
  return nullptr;
}

int topWarnCount(const vpe::ExtractResult& res) {
  int n = 0;
  for (const vpe::Diagnostic& d : res.diagnostics) {
    if (d.stage == "Top 연동") { ++n; }
  }
  return n;
}
}  // namespace

void VpeTopLinkUi::reset() {
  path.clear();
  status.clear();
  warn = false;
  choice.clear();
}

QString VpeTopLinkUi::moduleName(const vpe::ExtractResult& res,
                                 int moduleIndex) const {
  if (moduleIndex < 0 ||
      moduleIndex >= static_cast<int>(res.modules.size())) {
    return QString();
  }
  return QString::fromStdString(
      res.modules[static_cast<size_t>(moduleIndex)].name);
}

QVariantList VpeTopLinkUi::instanceList(const vpe::ExtractResult& res,
                                        int moduleIndex) const {
  QVariantList out;
  const vpe::ModuleTopLink* link =
      findLink(res, moduleName(res, moduleIndex));
  if (link == nullptr) { return out; }
  for (const vpe::TopInstanceLink& inst : link->instances) {
    out << QString::fromStdString(inst.path);
  }
  return out;
}

int VpeTopLinkUi::instanceIndex(const vpe::ExtractResult& res,
                                int moduleIndex) const {
  const vpe::ModuleTopLink* link =
      findLink(res, moduleName(res, moduleIndex));
  return link == nullptr ? 0 : link->selected;
}

void VpeTopLinkUi::refresh(const vpe::ExtractResult& res, int moduleIndex) {
  status.clear();
  warn = false;
  if (path.isEmpty()) { return; }
  const int warns = topWarnCount(res);
  const vpe::ModuleTopLink* link =
      findLink(res, moduleName(res, moduleIndex));
  if (link == nullptr || link->instances.empty()) {
    status = QString("인스턴스 없음");
    status += warns > 0 ? QString(" · 경고 %1건").arg(warns) : QString();
    warn = true;
    return;
  }
  status = QString("인스턴스 %1개").arg(link->instances.size());
  if (warns > 0) {
    status += QString(" · 경고 %1건").arg(warns);
    warn = true;
  }
}
