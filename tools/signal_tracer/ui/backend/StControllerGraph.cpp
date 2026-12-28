#include "backend/StAppController.h"
#include <QUrl>
#include "ErrorHint.h"
#include "backend/HierLoadBridge.h"
#include "tracer/GraphTraceHelpers.h"

StAppController::StAppController(HierAppController* hier, QObject* parent)
    : QObject(parent), hier_(hier) {
  load_ = new hierui::HierLoadBridge(this);
  initLoadBridge();
  statusText_ = QStringLiteral(
      "Hierarchy Extractor에서 폴더를 이미 여셨다면 [Hierarchy 캐시 사용] "
      "한 번으로 0초 만에 추적합니다. 또는 [폴더 열기]로 직접 여세요.");
  pushUi();
}

QString StAppController::normalizePath(const QString& pathOrUrl) const {
  const QUrl url(pathOrUrl);
  if (url.isLocalFile()) { return url.toLocalFile(); }
  return pathOrUrl;
}

void StAppController::failSettings(const QString& where, const QString& cause,
                                   const QString& solve) {
  errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings, where,
                                    cause, solve);
  pushUi();
}

void StAppController::adoptGraph(sig::DesignGraph g, bool fromHier,
                                 const QString& source) {
  graph_ = std::move(g);
  hasGraph_ = !graph_.topName.empty();
  usingHier_ = fromHier;
  sourceText_ = source;
  signalList_.clear();
  const std::vector<std::string> names = sig::listSignalNames(graph_);
  for (const std::string& n : names) {
    signalList_.push_back(QString::fromStdString(n));
  }
  hasTrace_ = false;
  trac_ = sig::TraceResult{};
  svgText_.clear();
  previewUrl_.clear();
  errorText_.clear();
  savedNote_.clear();
  refreshSuggestions();
  refreshCodeSources();
  statusText_ = QStringLiteral("Top %1 · 인스턴스 %2개 · 신호 %3개. "
                               "신호명을 검색하세요.")
      .arg(QString::fromStdString(graph_.topName))
      .arg(static_cast<int>(graph_.instances.size()))
      .arg(static_cast<int>(signalList_.size()));
  pushUi();
}
