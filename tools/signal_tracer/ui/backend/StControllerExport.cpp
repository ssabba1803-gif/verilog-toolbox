#include "backend/StAppController.h"
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QUrl>
#include <QUuid>
#include "ErrorHint.h"
#include "exporter/PptxEmitter.h"
#include "exporter/SvgEmitter.h"

void StAppController::buildPreview() {
  sig::SlideSpec spec;
  spec.result = trac_;
  spec.page = 1;
  spec.total = 1;
  svgText_ = QString::fromStdString(sig::emitSvg(spec));
  writePreview();
}

void StAppController::writePreview() {
  const QString dir = QDir::tempPath() +
      QStringLiteral("/verilog-toolbox-st-%1")
          .arg(QCoreApplication::applicationPid());
  QDir().mkpath(dir);
  previewSerial_++;
  const QString path =
      dir + QStringLiteral("/preview_%1.svg").arg(previewSerial_);
  QFile f(path);
  const QByteArray data = svgText_.toUtf8();
  const bool ok = f.open(QIODevice::WriteOnly) && f.write(data) == data.size();
  f.close();
  if (!ok) {
    previewUrl_.clear();
    return;
  }
  if (!lastPreviewPath_.isEmpty()) { QFile::remove(lastPreviewPath_); }
  lastPreviewPath_ = path;
  previewUrl_ = QUrl::fromLocalFile(path).toString();
}

void StAppController::savePptx(const QString& pathOrUrl) {
  if (!hasTrace_) {
    failSettings(QStringLiteral("PPTX 저장"),
        QStringLiteral("먼저 신호를 추적해 연결도를 만드세요."),
        QStringLiteral("신호명을 검색한 뒤 추적한 다음 저장하세요."));
    return;
  }
  QString path = normalizePath(pathOrUrl);
  if (!path.endsWith(".pptx", Qt::CaseInsensitive)) { path += ".pptx"; }
  sig::SlideSpec spec;
  spec.result = trac_;
  spec.page = 1;
  spec.total = 1;
  sig::PptxOptions opt;
  opt.title = "Signal Trace - " +
      (trac_.signal.empty() ? std::string("signal") : trac_.signal);
  const QString tempPath = QDir::tempPath() +
      QStringLiteral("/vt_st_%1.pptx")
          .arg(QUuid::createUuid().toString(QUuid::Id128));
  std::string err;
  if (!sig::writePptx(tempPath.toStdString(), {spec}, opt, &err)) {
    // 쓰다 만 임시 파일이 남지 않게 실패 반환 때도 지운다.
    QFile::remove(tempPath);
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        QFileInfo(path).fileName(), QString::fromStdString(err),
        QStringLiteral("저장 폴더 권한·경로를 확인하세요."));
    pushUi();
    return;
  }
  QFile in(tempPath);
  const bool readOk = in.open(QIODevice::ReadOnly);
  const QByteArray data = readOk ? in.readAll() : QByteArray();
  in.close();
  QFile::remove(tempPath);
  QSaveFile out(path);
  const bool ok = readOk && !data.isEmpty() &&
                  out.open(QIODevice::WriteOnly) &&
                  out.write(data) == data.size() && out.commit();
  if (!ok) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        QFileInfo(path).fileName(),
        QStringLiteral("PPTX 파일을 저장하지 못했습니다."),
        QStringLiteral("저장 폴더 권한·경로를 확인하세요."));
    pushUi();
    return;
  }
  savedNote_ = QStringLiteral("PPTX 저장(네이티브 편집 가능 4:3): ") + path;
  errorText_.clear();
  pushUi();
}
