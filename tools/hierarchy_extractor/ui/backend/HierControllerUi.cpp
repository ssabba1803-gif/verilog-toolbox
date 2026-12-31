#include "backend/HierAppController.h"
#include "backend/HierTreeModel.h"
#include "report/TreeText.h"

// 무거운 결과 파생 값(트리 텍스트·요약·미연결·진단)은 결과가 바뀔 때만
// 다시 만들고, 트리 행은 HierTreeModel에 한 번에(beginResetModel/endResetModel)
// 넘긴다. ui 맵에는 큰 목록을 넣지 않아 QML 바인딩 갱신이 가볍다.
void HierAppController::pushUi() {
  const bool fresh = !ui_.contains("treeText");
  const bool rowsCached = ui_.contains("_rowsValid");
  const QVariantMap prev = ui_;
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
  map.insert("topCandidates", topItems());
  map.insert("excludeText", excludeText_);
  map.insert("totalInstances", static_cast<int>(result_.nodes.size()));
  map.insert("maxDepth", result_.maxDepth);
  map.insert("moduleCount", static_cast<int>(result_.moduleDefs.size()));
  map.insert("errorCount", errors);
  map.insert("warningCount", warns);
  map.insert("unconnectedCount", static_cast<int>(result_.unconnected.size()));
  map.insert("elapsedText", QString::number(result_.elapsedMs, 'f', 1) +
                            QStringLiteral(" ms"));
  if (fresh) {
    map.insert("treeText", QString::fromStdString(hv::buildTreeText(result_)));
    map.insert("summaryLines", summaryLines());
    map.insert("unconnectedRows", unconnectedRows());
    map.insert("hasSyntax", hasSyntax_);
    map.insert("syntaxText", QString::fromStdString(syntax_.text));
    map.insert("syntaxSummary", syntaxSummary());
  } else {
    map.insert("treeText", prev.value("treeText"));
    map.insert("summaryLines", prev.value("summaryLines"));
    map.insert("unconnectedRows", prev.value("unconnectedRows"));
    map.insert("hasSyntax", prev.value("hasSyntax"));
    map.insert("syntaxText", prev.value("syntaxText"));
    map.insert("syntaxSummary", prev.value("syntaxSummary"));
  }
  int shown = 0;
  int matches = 0;
  if (rowsCached) {
    shown = prev.value("treeShown").toInt();
    matches = prev.value("searchCount").toInt();
  } else {
    treeModel_->setRows(treeRows(shown, matches));
  }
  map.insert("_rowsValid", true);
  map.insert("treeModel", QVariant::fromValue<QObject*>(treeModel_));
  map.insert("treeShown", shown);
  map.insert("depthValue", depthLimit_);
  map.insert("depthOptions", depthOptions());
  map.insert("nodeCountText", QStringLiteral("표시 %1 / 전체 %2 노드")
      .arg(shown).arg(static_cast<int>(result_.nodes.size())));
  map.insert("searchText", search_);
  map.insert("searchCount", matches);
  map.insert("excelUrl", suggestedUrl(".xlsx"));
  map.insert("treeUrl", suggestedUrl("_tree.txt"));
  map.insert("syntaxUrl", suggestedUrl("_syntax.txt"));
  map.insert("cacheSerial", cacheSerial_);
  map.insert("toastText", toastText_);
  map.insert("toastSerial", toastSerial_);
  map.insert("toastOk", toastOk_);
  ui_ = map;
  emit uiChanged();
}

void HierAppController::notifyToast(const QString& text, bool ok) {
  toastText_ = text;
  toastOk_ = ok;
  ++toastSerial_;
  pushUi();
}
