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

// 하단 오류·점검 목록에서 원본 포트 행(필터 무관)으로 소스 미리보기를 연다.
QVariantMap VpeAppController::checkSnippetForPort(int portIndex) const {
  QVariantMap out;
  out.insert("ok", false);
  out.insert("error", QStringLiteral("선택한 포트가 없습니다."));
  if (currentModule_ < 0 ||
      currentModule_ >= static_cast<int>(result_.modules.size())) {
    return out;
  }
  const auto& ports =
      result_.modules[static_cast<size_t>(currentModule_)].ports;
  if (portIndex < 0 || portIndex >= static_cast<int>(ports.size())) {
    return out;
  }
  return buildCheckSnippet(ports[static_cast<size_t>(portIndex)]);
}
