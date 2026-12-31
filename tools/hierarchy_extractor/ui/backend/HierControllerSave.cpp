#include "backend/HierAppController.h"
#include <QFileInfo>
#include <QSaveFile>
#include "ErrorHint.h"
#include "exporter/HierXlsxWriter.h"
#include "report/ReportBook.h"
#include "report/TreeText.h"

bool HierAppController::writeText(const QString& path, const QString& text,
                                  const QString& what) {
  savedNote_.clear();
  if (path.isEmpty()) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings, what,
        QStringLiteral("저장 경로가 비어 있습니다."),
        QStringLiteral("저장 위치를 다시 선택하세요."));
    notifyToast(QStringLiteral("저장 실패 · %1 저장 경로가 비어 있습니다")
                    .arg(what), false);
    return false;
  }
  QSaveFile out(path);
  const QByteArray data = text.toUtf8();
  const bool ok = out.open(QIODevice::WriteOnly) &&
                  out.write(data) == data.size() && out.commit();
  if (!ok) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        what, QStringLiteral("파일을 쓰지 못했습니다: ") + out.errorString(),
        QStringLiteral("폴더 권한과 다른 프로그램의 잠금을 확인하세요."));
    notifyToast(QStringLiteral("저장 실패 · %1").arg(QFileInfo(path).fileName()),
                false);
    return false;
  }
  savedNote_ = what + QStringLiteral(" 저장: ") + path;
  notifyToast(QStringLiteral("저장 완료 · %1  ·  %2")
                  .arg(QFileInfo(path).fileName(),
                       QFileInfo(path).absolutePath()));
  return true;
}

void HierAppController::saveExcel(const QString& pathOrUrl) {
  if (!result_.ok) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        inputLabel_, QStringLiteral("먼저 폴더를 열어 계층을 추출하세요."),
        QStringLiteral("[폴더 열기] 후 [Excel 저장]을 누르세요."));
    notifyToast(QStringLiteral("저장 실패 · 먼저 폴더를 열어 계층을 추출하세요"),
                false);
    return;
  }
  QString path = normalizePath(pathOrUrl);
  if (!path.endsWith(".xlsx", Qt::CaseInsensitive)) { path += ".xlsx"; }
  const hv::ReportBook book = hv::buildReportBook(result_, depthLimit_);
  QString err;
  if (!hv::writeReportXlsx(path, book, err)) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        QFileInfo(path).fileName(), err,
        QStringLiteral("저장 폴더 권한·경로를 확인하세요."));
    notifyToast(QStringLiteral("저장 실패 · %1").arg(QFileInfo(path).fileName()),
                false);
    return;
  }
  savedNote_ = QStringLiteral("Excel 4시트 저장: ") + path;
  errorText_.clear();
  notifyToast(QStringLiteral("저장 완료 · %1  ·  %2")
                  .arg(QFileInfo(path).fileName(),
                       QFileInfo(path).absolutePath()));
}

void HierAppController::saveTreeTxt(const QString& pathOrUrl) {
  if (!result_.ok) {
    notifyToast(QStringLiteral("저장 실패 · 먼저 폴더를 열어 계층을 추출하세요"),
                false);
    return;
  }
  writeText(normalizePath(pathOrUrl),
            QString::fromStdString(hv::buildTreeText(result_, depthLimit_)),
            QStringLiteral("트리 .txt"));
}

void HierAppController::saveSyntaxTxt(const QString& pathOrUrl) {
  if (!hasInput_) {
    notifyToast(QStringLiteral("저장 실패 · 먼저 폴더를 여세요"), false);
    return;
  }
  syntax_ = hv::runFolderSyntaxCheck(cfg_);
  hasSyntax_ = true;
  ui_ = QVariantMap();  // 문법 검사 결과가 바뀌어 pushUi 캐시를 버린다
  writeText(normalizePath(pathOrUrl),
            QString::fromStdString(syntax_.text),
            QStringLiteral("폴더 전체 문법 검사 .txt"));
}
