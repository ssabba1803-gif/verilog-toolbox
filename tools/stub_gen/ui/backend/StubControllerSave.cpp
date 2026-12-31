#include <QDir>
#include <QFileInfo>
#include <QSaveFile>
#include <QUrl>
#include "ErrorHint.h"
#include "backend/StubAppController.h"

QString StubAppController::stubPathForInput() const {
  if (inputPath_.isEmpty()) { return QString(); }
  const QFileInfo fi(inputPath_);
  const QString base = fi.completeBaseName() + QStringLiteral("_stub.v");
  return QDir(fi.absolutePath()).filePath(base);
}

bool StubAppController::writeStub(const QString& path, const QString& verb) {
  const QFileInfo target(path);
  const QFileInfo src(inputPath_);
  if (src.exists() && target.absoluteFilePath() == src.absoluteFilePath()) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Settings, target.fileName(),
        QStringLiteral("원본 .v 파일은 수정하지 않습니다."),
        QStringLiteral("다른 이름(예: 원본명_stub.v)으로 저장하세요."));
    statusText_ = QStringLiteral("원본 파일에는 저장할 수 없습니다.");
    notifyToast(QStringLiteral("%1 실패 · %2").arg(verb, target.fileName()),
                false);
    return false;
  }
  regenerate();
  if (code_.isEmpty()) {
    statusText_ = QStringLiteral("생성할 스텁 코드가 없습니다.");
    notifyToast(QStringLiteral("%1 실패 · %2").arg(verb, target.fileName()),
                false);
    return false;
  }
  QSaveFile out(path);
  if (!out.open(QIODevice::WriteOnly)) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, target.fileName(),
        QStringLiteral("스텁 파일을 쓸 수 없습니다."),
        QStringLiteral("폴더 권한과 파일이 열려 있지 않은지 확인하세요."));
    statusText_ = QStringLiteral("저장하지 못했습니다.");
    notifyToast(QStringLiteral("%1 실패 · %2").arg(verb, target.fileName()),
                false);
    return false;
  }
  const QByteArray bytes = code_.toUtf8();
  const bool wrote = out.write(bytes) == bytes.size();
  if (!wrote || !out.commit()) {
    out.cancelWriting();
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, target.fileName(),
        QStringLiteral("스텁 파일 저장을 마무리하지 못했습니다."),
        QStringLiteral("디스크 공간과 폴더 권한을 확인하세요."));
    statusText_ = QStringLiteral("저장하지 못했습니다.");
    notifyToast(QStringLiteral("%1 실패 · %2").arg(verb, target.fileName()),
                false);
    return false;
  }
  savedPath_ = path;
  errorText_.clear();
  statusText_ = QStringLiteral("스텁 저장 완료: %1").arg(path);
  notifyToast(QStringLiteral("%1 완료 · %2  ·  %3")
                  .arg(verb, target.fileName(), target.absolutePath()));
  return true;
}

void StubAppController::run() {
  if (!hasFile_) {
    statusText_ = QStringLiteral("먼저 Verilog(.v) 파일을 여세요.");
    notifyToast(QStringLiteral("실행 실패 · 먼저 Verilog(.v) 파일을 여세요"),
                false);
    return;
  }
  writeStub(stubPathForInput(), QStringLiteral("실행"));
}

void StubAppController::saveStub(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    notifyToast(QStringLiteral("저장 실패 · 저장 경로가 비어 있습니다"), false);
    return;
  }
  writeStub(path, QStringLiteral("저장"));
}
