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
}  // namespace

void VpeTopLinkUi::reset() {
  path.clear();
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
