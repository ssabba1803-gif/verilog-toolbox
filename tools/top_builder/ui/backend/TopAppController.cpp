#include "backend/TopAppController.h"
#include <QUrl>
#include "backend/TopPipeline.h"
#include "parser/TopNameRule.h"

TopAppController::TopAppController(QObject* parent) : QObject(parent) {
  topNameError_ = top::topModuleNameError(topName_);
  statusText_ = QStringLiteral(
      "폴더를 끌어다 놓거나 [폴더 열기]를 눌러 su<숫자>_<모듈명>.xlsx 파일을 "
      "찾으세요.");
  pipeline_ = std::make_unique<TopPipelineRunner>();
  connect(pipeline_.get(), &TopPipelineRunner::changed,
          this, &TopAppController::onPipelineChanged);
  connect(pipeline_.get(), &TopPipelineRunner::finished,
          this, &TopAppController::onPipelineFinished);
  connect(&watcher_, &toolbox::FileWatchGuard::fileStable,
          this, &TopAppController::onWatchedStable);
  pushUi();
}

TopAppController::~TopAppController() = default;

QString TopAppController::normalizePath(const QString& pathOrUrl) const {
  const QUrl url(pathOrUrl);
  if (url.isLocalFile()) { return url.toLocalFile(); }
  return pathOrUrl;
}
