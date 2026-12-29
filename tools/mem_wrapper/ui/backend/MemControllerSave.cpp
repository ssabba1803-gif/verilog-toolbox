#include "backend/MemAppController.h"
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include "ErrorHint.h"
#include "api/MemBuilder.h"

bool MemAppController::writeText(const QString& path, const QString& text) {
  QSaveFile f(path);
  if (!f.open(QIODevice::WriteOnly)) { return false; }
  const QByteArray data = text.toUtf8();
  if (f.write(data) != data.size()) { return false; }
  return f.commit();
}

namespace {
QString stageName(const QString& dir, int tag) {
  return QDir(dir).filePath(QString(".mem_stage_%1_%2_%3")
      .arg(QCoreApplication::applicationPid())
      .arg(QDateTime::currentMSecsSinceEpoch())
      .arg(tag));
}

// 교체 도중 실패: 새로 바꾼 파일은 지우고 옮겨 둔 원본을 되돌린다.
void rollback(const QString& dir, const QStringList& names,
              const QStringList& done, const QStringList& backups,
              const QStringList& stages) {
  for (int i = 0; i < done.size(); ++i) {
    const int idx = done.at(i).toInt();
    QFile::remove(QDir(dir).filePath(names.at(idx)));
    const QString& bak = backups.at(i);
    if (!bak.isEmpty()) {
      QFile::rename(bak, QDir(dir).filePath(names.at(idx)));
    }
  }
  for (const QString& s : stages) { QFile::remove(s); }
}

void restoreBackup(const QString& bak, const QString& dest) {
  if (!bak.isEmpty()) { QFile::rename(bak, dest); }
}
}  // namespace

void MemAppController::saveAll(const QString& pathOrUrl) {
  QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    failSettings("저장", "저장할 위치가 비어 있습니다.",
                 "저장 위치를 지정하세요.");
    return;
  }
  if (!codeReady_) {
    failSettings("저장", "아직 저장할 래퍼가 없습니다.",
                 "먼저 Excel(.xlsx) 파일을 열어 미리보기를 만드세요.");
    return;
  }
  const QString dir = QFileInfo(path).absolutePath();
  const QString mod = last_.moduleName;
  QStringList names{mod + ".v", last_.tclName};
  QStringList texts{last_.verilog, last_.tcl};
  if (last_.hasInit) {
    names << last_.hexName << last_.coeName;
    texts << last_.hexText << last_.coeText;
  }
  QStringList stages;
  for (int i = 0; i < names.size(); ++i) {
    const QString sp = stageName(dir, i);
    if (!writeText(sp, texts.at(i))) {
      for (const QString& s : stages) { QFile::remove(s); }
      savedPath_.clear();
      errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
          names.at(i),
          "파일을 저장할 수 없습니다: " +
              QDir::toNativeSeparators(QDir(dir).filePath(names.at(i))),
          "폴더 권한과 파일이 다른 프로그램에서 열려 있지 않은지 확인하세요.");
      pushUi();
      return;
    }
    stages << sp;
  }
  QStringList done;
  QStringList backups;
  for (int i = 0; i < names.size(); ++i) {
    const QString dest = QDir(dir).filePath(names.at(i));
    QString bak;
    const bool hadOld = QFileInfo::exists(dest);
    if (hadOld) { bak = stageName(dir, 100 + i); }
    const bool movedOld = !hadOld || QFile::rename(dest, bak);
    if (!movedOld) {
      rollback(dir, names, done, backups, stages);
      savedPath_.clear();
      errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
          names.at(i), "기존 파일을 옮길 수 없습니다: " + dest,
          "Excel에서 파일을 열고 있지 않은지 확인하세요.");
      pushUi();
      return;
    }
    const bool placed = QFile::rename(stages.at(i), dest);
    if (!placed) {
      restoreBackup(bak, dest);
      rollback(dir, names, done, backups, stages);
      savedPath_.clear();
      errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
          names.at(i), "파일을 저장할 수 없습니다: " + dest,
          "폴더 권한과 파일이 다른 프로그램에서 열려 있지 않은지 확인하세요.");
      pushUi();
      return;
    }
    done << QString::number(i);
    backups << bak;
  }
  for (const QString& b : backups) { QFile::remove(b); }
  savedPath_ = QDir(dir).filePath(mod + ".v");
  errorText_.clear();
  statusText_ = "저장했습니다: " + QDir::toNativeSeparators(dir) + " (" +
                names.join(", ") + ")";
  pushUi();
}

void MemAppController::saveTemplate(const QString& pathOrUrl) {
  QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    failSettings("템플릿 다운로드", "저장할 템플릿 경로가 비어 있습니다.",
                 "저장 위치를 지정하세요.");
    return;
  }
  if (QFileInfo(path).suffix().isEmpty()) { path += ".xlsx"; }
  QString err;
  if (!mem::writeTemplate(path, err)) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        QFileInfo(path).fileName(), err,
        "폴더 권한과 파일이 열려 있지 않은지 확인하세요.");
    pushUi();
    return;
  }
  errorText_.clear();
  statusText_ = "5종 예시가 든 템플릿을 저장했습니다: " + path;
  pushUi();
}
