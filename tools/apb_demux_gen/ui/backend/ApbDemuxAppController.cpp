#include "backend/ApbDemuxAppController.h"
#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>
#include <QUrl>
#include "ErrorHint.h"
#include "api/DemuxBuilder.h"

namespace {
const char* kSaveDirKey = "apb_demux_gen/saveDir";
}  // namespace

ApbDemuxAppController::ApbDemuxAppController(QObject* parent)
    : QObject(parent) {
  statusText_ = QStringLiteral(
      "Excel(.xlsx)을 여세요. [Excel 템플릿 다운로드]로 샘플 양식을 "
      "받을 수 있습니다.");
  const QString saved = settings_.value(QLatin1String(kSaveDirKey)).toString();
  if (!saved.isEmpty() && QDir(saved).exists()) {
    saveDir_ = saved;
    hasSaveDir_ = true;
  } else {
    saveDir_ = QStandardPaths::writableLocation(
        QStandardPaths::DocumentsLocation);
    if (saveDir_.isEmpty()) { saveDir_ = QDir::homePath(); }
  }
  pushUi();
}

QString ApbDemuxAppController::normalizePath(const QString& pathOrUrl) const {
  const QUrl url(pathOrUrl);
  if (url.isLocalFile()) { return url.toLocalFile(); }
  return pathOrUrl;
}

QString ApbDemuxAppController::templateSuggestedUrl() const {
  QString dir = QStandardPaths::writableLocation(
      QStandardPaths::DocumentsLocation);
  if (!inputPath_.isEmpty()) { dir = QFileInfo(inputPath_).absolutePath(); }
  if (dir.isEmpty()) { dir = QDir::homePath(); }
  return QUrl::fromLocalFile(
      QDir(dir).filePath(QStringLiteral("apb_demux_template.xlsx")))
      .toString();
}

void ApbDemuxAppController::loadFile(const QString& path) {
  inputPath_ = path;
  fileName_ = QFileInfo(path).fileName();
  selectedRow_ = -1;
  filterSubTop_.clear();
  needFolder_ = false;
  fileErrorText_.clear();
  const bool ok = apb_demux::buildFromExcel(path, result_);
  hasFile_ = !result_.rows.isEmpty();
  activeSubTop_ = result_.subTops.isEmpty() ? QString()
                                            : result_.subTops.first();
  if (!hasFile_ && !result_.issues.isEmpty()) {
    fileErrorText_ = result_.issues.first().toText();
    statusText_ = QStringLiteral("파일을 읽지 못했습니다. 아래 안내를 "
                                 "확인하세요.");
  } else if (ok) {
    statusText_ = QString("%1행 · %2개 SubTop — 연결도를 확인하고 "
                          "[생성/저장]을 누르세요.")
                      .arg(result_.rows.size()).arg(result_.subTops.size());
  } else {
    statusText_ = QString("오류 %1건 — Excel을 수정한 뒤 새로고침(↻)하세요 "
                          "(생성 차단).").arg(result_.errorCount());
  }
  renderDiagram();
  pushUi();
}

void ApbDemuxAppController::openFile(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    statusText_ = QStringLiteral("열 파일 경로가 비어 있습니다.");
    pushUi();
    return;
  }
  if (QFileInfo(path).suffix().toLower() != QLatin1String("xlsx")) {
    result_ = apb_demux::DemuxResult();
    hasFile_ = false;
    selectedRow_ = -1;
    inputPath_.clear();
    fileName_ = QFileInfo(path).fileName();
    activeSubTop_.clear();
    diagramSvg_.clear();
    diagramUrl_.clear();
    fileErrorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        fileName_, QStringLiteral("Excel(.xlsx) 파일만 지원합니다."),
        QStringLiteral("[Excel 템플릿 다운로드]로 받은 .xlsx 양식을 여세요."));
    statusText_ = QStringLiteral("파일을 읽지 못했습니다.");
    pushUi();
    return;
  }
  loadFile(path);
}

void ApbDemuxAppController::refresh() {
  if (inputPath_.isEmpty()) {
    statusText_ = QStringLiteral("새로고침할 Excel 파일이 없습니다.");
    pushUi();
    return;
  }
  if (!QFileInfo::exists(inputPath_)) {
    statusText_ = QStringLiteral("Excel 파일이 이동되었거나 삭제되었습니다.");
    pushUi();
    return;
  }
  loadFile(inputPath_);
}

void ApbDemuxAppController::saveTemplate(const QString& pathOrUrl) {
  QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    statusText_ = QStringLiteral("저장할 템플릿 경로가 비어 있습니다.");
    pushUi();
    return;
  }
  if (QFileInfo(path).suffix().isEmpty()) { path += QStringLiteral(".xlsx"); }
  QString error;
  if (!apb_demux::writeTemplate(path, error)) {
    statusText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        QFileInfo(path).fileName(), error,
        QStringLiteral("폴더 권한과 파일이 열려 있지 않은지 확인하세요."));
    pushUi();
    return;
  }
  statusText_ = QStringLiteral("템플릿을 저장했습니다: ") +
                QDir::toNativeSeparators(path);
  pushUi();
}
