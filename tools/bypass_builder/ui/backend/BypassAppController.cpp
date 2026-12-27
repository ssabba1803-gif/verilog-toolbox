#include "backend/BypassAppController.h"
#include <QDir>
#include <QStandardPaths>
#include <QUrl>

BypassAppController::BypassAppController(QObject* parent) : QObject(parent) {
  statusText_ = QStringLiteral(
      "① .v 또는 5/6열 .xlsx 파일을 여세요. output 행의 Bypass 칸만 채우면 "
      "대체 모듈을 만듭니다.");
  connect(&watcher_, &toolbox::FileWatchGuard::fileStable,
          this, &BypassAppController::onWatchedFileStable);
  pushUi();
}

QString BypassAppController::normalizePath(const QString& pathOrUrl) const {
  const QUrl url(pathOrUrl);
  if (url.isLocalFile()) { return url.toLocalFile(); }
  return pathOrUrl;
}

void BypassAppController::applyResult(const bypass::BypassResult& res) {
  last_ = res;
  codeReady_ = res.ok;
  errorText_ = res.ok ? QString() : res.errorText();
  const QFileInfo info(inputPath_);
  if (res.outputName.isEmpty()) {
    suggestedUrl_.clear();
    return;
  }
  suggestedUrl_ = QUrl::fromLocalFile(
      info.absolutePath() + "/" + res.outputName + ".v").toString();
}

QString BypassAppController::templateSuggestedUrl() const {
  QString dir;
  QString base = QStringLiteral("bypass_template.xlsx");
  if (hasFile_ && !inputPath_.isEmpty() &&
      !last_.design.moduleName.isEmpty()) {
    dir = QFileInfo(inputPath_).absolutePath();
    base = last_.design.moduleName + "_bypass_template.xlsx";
  } else {
    dir = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    if (dir.isEmpty()) { dir = QDir::homePath(); }
  }
  return QUrl::fromLocalFile(QDir(dir).filePath(base)).toString();
}

QVariantList BypassAppController::rulesToVariant() const {
  QVariantList list;
  for (const bypass::Rule& r : last_.rules) {
    QVariantMap m;
    m.insert("outName", r.outName);
    m.insert("assignText", r.assignText);
    m.insert("excelRow", r.excelRow);
    QString key = "zero";
    QString label = QStringLiteral("0");
    if (r.kind == bypass::Rule::Direct) {
      key = "direct";
      label = QStringLiteral("직결");
    }
    if (r.kind == bypass::Rule::PreadyOne) {
      key = "pready";
      label = QStringLiteral("PREADY=1");
    }
    if (r.kind == bypass::Rule::Constant) {
      key = "const";
      label = QStringLiteral("상수");
    }
    m.insert("kindKey", key);
    m.insert("badge", label);
    list.append(m);
  }
  return list;
}
