#include "backend/TopAppController.h"
#include <QDir>
#include <QFileInfo>
#include <QUrl>
#include "ErrorHint.h"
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
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        "연결 블록도 저장", "오류 없이 조립된 뒤에만 블록도 SVG를 저장할 수 있습니다.",
        "오류를 고친 뒤 [▶ 실행]을 누르세요.");
    setNotice("error", "저장 실패 — 오류 없이 조립된 뒤에만 블록도 SVG를 "
                       "저장할 수 있습니다");
    pushUi();
    return;
  }
  const QString svg = top::buildBlockSvg(topName_, last_.modules, last_.nets);
  QString err;
  if (!top::saveTextFileSafely(path, svg, err)) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        QFileInfo(path).fileName(), err,
        "폴더 권한과 파일이 열려 있지 않은지 확인하세요.");
    setNotice("error", "저장 실패 — " + err);
    pushUi();
    return;
  }
  errorText_.clear();
  statusText_ = "저장 완료 · " + path;
  setNotice("ok", statusText_);
  pushUi();
}

void TopAppController::saveConstraints(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty() || !last_.ok || code_.isEmpty()) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        "제약 초안 저장", "오류 없이 조립된 뒤에만 제약 초안을 저장할 수 있습니다.",
        "오류를 고친 뒤 [▶ 실행]을 누르세요.");
    setNotice("error", "저장 실패 — 오류 없이 조립된 뒤에만 제약 초안을 "
                       "저장할 수 있습니다");
    pushUi();
    return;
  }
  const bool xdc = suffixOf(path) == QLatin1String("xdc");
  const QString text = top::buildConstraintDraft(topName_, last_.nets, xdc);
  QString err;
  if (!top::saveTextFileSafely(path, text, err)) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        QFileInfo(path).fileName(), err,
        "폴더 권한과 파일이 열려 있지 않은지 확인하세요.");
    setNotice("error", "저장 실패 — " + err);
    pushUi();
    return;
  }
  errorText_.clear();
  statusText_ = "저장 완료 · " + path;
  setNotice("ok", statusText_);
  pushUi();
}
