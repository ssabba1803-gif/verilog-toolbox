#include "backend/MemAppController.h"
#include <QDir>
#include <QStandardPaths>
#include <QUrl>
#include "ErrorHint.h"

MemAppController::MemAppController(QObject* parent) : QObject(parent) {
  statusText_ = QStringLiteral(
      "① Excel(.xlsx)을 여세요. [템플릿 다운로드]로 5종 예시 양식을 받을 수 "
      "있습니다.");
  connect(&watcher_, &toolbox::FileWatchGuard::fileStable,
          this, &MemAppController::onWatchedFileStable);
  pushUi();
}

QString MemAppController::normalizePath(const QString& pathOrUrl) const {
  const QUrl url(pathOrUrl);
  if (url.isLocalFile()) { return url.toLocalFile(); }
  return pathOrUrl;
}

void MemAppController::failSettings(const QString& where,
                                    const QString& cause,
                                    const QString& action) {
  errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings, where,
                                    cause, action);
  pushUi();
}

QString MemAppController::templateSuggestedUrl() const {
  QString dir;
  QString base = QStringLiteral("mem_wrapper_template.xlsx");
  if (hasFile_ && !inputPath_.isEmpty() &&
      !last_.moduleName.isEmpty()) {
    dir = QFileInfo(inputPath_).absolutePath();
    base = last_.moduleName + "_template.xlsx";
  } else {
    dir = QStandardPaths::writableLocation(
        QStandardPaths::DocumentsLocation);
    if (dir.isEmpty()) { dir = QDir::homePath(); }
  }
  return QUrl::fromLocalFile(QDir(dir).filePath(base)).toString();
}

QString MemAppController::convertErrorText(const QString& path,
                                           const QString& err) const {
  const int at = err.indexOf(QStringLiteral("\n해결: "));
  const QString where = QFileInfo(path).fileName();
  if (at < 0) {
    return toolbox::formatError(toolbox::ErrorTarget::ExcelFile, where,
                                err, QString());
  }
  return toolbox::formatError(toolbox::ErrorTarget::ExcelFile, where,
                              err.left(at), err.mid(at + 5));
}

QVariantList MemAppController::portsToVariant() const {
  QVariantList list;
  for (const mem::MemPort& p : last_.ports) {
    QVariantMap m;
    m.insert("signal", p.signal);
    m.insert("role", p.role);
    m.insert("dir", p.direction);
    m.insert("width", p.width);
    m.insert("auto", p.roleAuto);
    list.append(m);
  }
  return list;
}

void MemAppController::applyResult(const mem::MemResult& res) {
  last_ = res;
  codeReady_ = res.ok;
  errorText_ = res.ok ? QString() : res.errorText();
  if (res.moduleName.isEmpty()) {
    suggestedUrl_.clear();
    return;
  }
  suggestedUrl_ = QUrl::fromLocalFile(
      QFileInfo(inputPath_).absolutePath() + "/" + res.outputName)
          .toString();
}
