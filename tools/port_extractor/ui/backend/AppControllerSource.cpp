#include "VpeAppController.h"
#include "SourceSnippet.h"

QVariantMap VpeAppController::checkSnippet(int visibleRow) const {
  const vpe::PortInfo* p = preview_->portAt(visibleRow);
  if (p == nullptr) {
    QVariantMap out;
    out.insert("ok", false);
    out.insert("error", QStringLiteral("선택한 포트가 없습니다."));
    return out;
  }
  return buildCheckSnippet(*p);
}
