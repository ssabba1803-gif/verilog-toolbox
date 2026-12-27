#include "backend/StAppController.h"
#include <QDir>
#include <QStandardPaths>
#include <QUrl>

QString StAppController::pptxSuggestedUrl() const {
  QString dir = QStandardPaths::writableLocation(
      QStandardPaths::DocumentsLocation);
  if (dir.isEmpty()) { dir = QDir::homePath(); }
  QString base = trac_.signal.empty() ? QStringLiteral("signal_trace")
                                      : QString::fromStdString(trac_.signal);
  base.replace('[', '_').replace(']', ' ').replace(':', '_');
  base = base.trimmed();
  return QUrl::fromLocalFile(QDir(dir).filePath(base + "_trace.pptx"))
      .toString();
}

void StAppController::pushUi() {
  QVariantMap map;
  map.insert("hasGraph", hasGraph_);
  map.insert("usingHier", usingHier_);
  map.insert("sourceText", sourceText_);
  map.insert("topName", QString::fromStdString(graph_.topName));
  map.insert("instanceCount", static_cast<int>(graph_.instances.size()));
  map.insert("endpointCount", static_cast<int>(graph_.endpoints.size()));
  map.insert("signalCount", static_cast<int>(signalList_.size()));
  map.insert("query", query_);
  map.insert("suggestions", suggestions_);
  map.insert("hasTrace", hasTrace_);
  map.insert("signalText", signalText());
  map.insert("found", trac_.found);
  map.insert("driverCount", static_cast<int>(trac_.drivers.size()));
  map.insert("loadCount", static_cast<int>(trac_.loads.size()));
  map.insert("topInCount", static_cast<int>(trac_.topIns.size()));
  map.insert("topOutCount", static_cast<int>(trac_.topOuts.size()));
  map.insert("wireCount", static_cast<int>(trac_.wires.size()));
  map.insert("rows", buildRows());
  QStringList warns;
  for (const std::string& w : trac_.warnings) {
    warns.push_back(QString::fromStdString(w));
  }
  map.insert("warnings", warns);
  map.insert("previewUrl", previewUrl_);
  map.insert("elapsedText", QString::number(trac_.elapsedMs, 'f', 2) +
                            QStringLiteral(" ms"));
#ifdef ST_HAS_SVG
  map.insert("canPng", true);
#else
  map.insert("canPng", false);
#endif
  map.insert("statusText", statusText_);
  map.insert("errorText", errorText_);
  map.insert("savedNote", savedNote_);
  map.insert("pptxUrl", pptxSuggestedUrl());
  map.insert("hierarchyAvailable", hier_ != nullptr && hier_->hasResult());
  ui_ = map;
  emit uiChanged();
}
