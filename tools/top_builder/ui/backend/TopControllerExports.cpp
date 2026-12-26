#include "backend/TopAppController.h"
#include <QFileInfo>
#include <QUrl>
#include "generator/ConstraintDraft.h"
#include "generator/SvgGenerator.h"
#include "io/SafeSave.h"

namespace {
QString suffixOf(const QString& path) {
  return QFileInfo(path).suffix().toLower();
}
}  // namespace

QVariantList TopAppController::warningsToVariant() const {
  QVariantList list;
  for (const top::LintWarning& w : last_.warnings) {
    QVariantMap m;
    m.insert("where", w.whereText());
    m.insert("signal", w.signal);
    m.insert("message", w.message);
    m.insert("hint", w.hint);
    m.insert("text", w.toText());
    list.append(m);
  }
  return list;
}

void TopAppController::saveBlockDiagram(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty() || !last_.ok || code_.isEmpty()) {
    errorText_ = "오류 없이 조립된 뒤에만 블록도 SVG를 저장할 수 있습니다.";
    pushUi();
    return;
  }
  const QString svg = top::buildBlockSvg(topName_, last_.modules, last_.nets);
  QString err;
  if (!top::saveTextFileSafely(path, svg, err)) {
    errorText_ = err;
    pushUi();
    return;
  }
  errorText_.clear();
  statusText_ = "블록도 SVG를 저장했습니다: " + path;
  pushUi();
}

void TopAppController::saveConstraints(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty() || !last_.ok || code_.isEmpty()) {
    errorText_ = "오류 없이 조립된 뒤에만 제약 초안을 저장할 수 있습니다.";
    pushUi();
    return;
  }
  const bool xdc = suffixOf(path) == QLatin1String("xdc");
  const QString text = top::buildConstraintDraft(topName_, last_.nets, xdc);
  QString err;
  if (!top::saveTextFileSafely(path, text, err)) {
    errorText_ = err;
    pushUi();
    return;
  }
  errorText_.clear();
  statusText_ = "제약 초안을 저장했습니다: " + path;
  pushUi();
}
