#include "backend/HierAppController.h"
#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>
#include <QUrl>
#include "ErrorHint.h"
#include "report/TreeText.h"

HierAppController::HierAppController(QObject* parent) : QObject(parent) {
  statusText_ = QStringLiteral(
      "① RTL 폴더(.v/.sv) · .f filelist · 여러 파일을 여세요. "
      "헤더(.vh/.svh) 폴더는 자동 +incdir+로 등록됩니다.");
  pushUi();
}

QString HierAppController::normalizePath(const QString& pathOrUrl) const {
  const QUrl url(pathOrUrl);
  if (url.isLocalFile()) { return url.toLocalFile(); }
  return pathOrUrl;
}

QString HierAppController::suggestedUrl(const QString& suffix) const {
  QString dir;
  if (hasInput_ && !inputPath_.isEmpty()) {
    const QFileInfo fi(inputPath_);
    dir = fi.isDir() ? fi.absoluteFilePath() : fi.absolutePath();
  }
  if (dir.isEmpty()) {
    dir = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
  }
  if (dir.isEmpty()) { dir = QDir::homePath(); }
  const QString base =
      (inputLabel_.isEmpty() ? QStringLiteral("hierarchy") : inputLabel_) +
      suffix;
  return QUrl::fromLocalFile(QDir(dir).filePath(base)).toString();
}

void HierAppController::pushUi() {
  QVariantMap map;
  int errors = 0;
  int warns = 0;
  for (const hv::DiagnosticItem& d : result_.diagnostics) {
    if (d.severity == "ERROR") { errors++; } else { warns++; }
  }
  map.insert("hasInput", hasInput_);
  map.insert("hasResult", result_.ok);
  map.insert("inputLabel", inputLabel_);
  map.insert("inputPath", inputPath_);
  map.insert("statusText", statusText_);
  map.insert("errorText", errorText_);
  map.insert("savedNote", savedNote_);
  map.insert("selectedTop", QString::fromStdString(result_.selectedTop));
  map.insert("topCandidates", toVariantList(result_.topCandidates));
  map.insert("excludeText", excludeText_);
  map.insert("definesText", definesText_);
  map.insert("totalInstances", static_cast<int>(result_.nodes.size()));
  map.insert("maxDepth", result_.maxDepth);
  map.insert("moduleCount", static_cast<int>(result_.moduleDefs.size()));
  map.insert("errorCount", errors);
  map.insert("warningCount", warns);
  map.insert("unconnectedCount", static_cast<int>(result_.unconnected.size()));
  map.insert("elapsedText", QString::number(result_.elapsedMs, 'f', 1) +
                            QStringLiteral(" ms"));
  map.insert("treeText", QString::fromStdString(hv::buildTreeText(result_)));
  map.insert("summaryLines", summaryLines());
  map.insert("unconnectedRows", unconnectedRows());
  map.insert("diagItems", diagItems());
  map.insert("hasSyntax", hasSyntax_);
  map.insert("syntaxText", QString::fromStdString(syntax_.text));
  map.insert("syntaxSummary", syntaxSummary());
  int shown = 0, matches = 0;
  const QVariantList rows = treeRows(shown, matches);
  map.insert("depthValue", depthLimit_);
  map.insert("depthOptions", depthOptions());
  map.insert("nodeCountText", QStringLiteral("표시 %1 / 전체 %2 노드")
      .arg(shown).arg(static_cast<int>(result_.nodes.size())));
  map.insert("searchText", search_);
  map.insert("searchCount", matches);
  map.insert("treeRows", rows);
  map.insert("recentFiles", recent_.entries());
  map.insert("excelUrl", suggestedUrl(".xlsx"));
  map.insert("treeUrl", suggestedUrl("_tree.txt"));
  map.insert("fUrl", suggestedUrl("_used.f"));
  map.insert("syntaxUrl", suggestedUrl("_syntax.txt"));
  map.insert("cacheSerial", cacheSerial_);
  ui_ = map;
  emit uiChanged();
}
