#include "backend/ApbDemuxAppController.h"
#include <QDir>
#include <QSet>
#include <QUrl>
#include "diagram/DemuxDiagram.h"
#include "generator/TopGen.h"
#include "validator/SubTopRules.h"

namespace {

QVector<int> visibleRows(const apb_demux::DemuxResult& res,
                         const QString& active) {
  QVector<int> out;
  if (active.isEmpty()) {
    for (int i = 0; i < res.rows.size(); ++i) { out.append(i); }
    return out;
  }
  if (active != apb_demux::topDiagramKey()) {
    return res.groups.value(active);
  }
  QSet<int> seen;
  for (const QString& sub : res.subTops) {
    for (int idx : apb_demux::subrules::uniqueRows(res, sub)) {
      seen.insert(idx);
    }
  }
  for (int i = 0; i < res.rows.size(); ++i) {
    if (seen.contains(i)) { out.append(i); }
  }
  return out;
}

QString scopeTextFor(const apb_demux::DemuxResult& res,
                     const apb_demux::Row& r) {
  if (r.common()) {
    return QString("모든 SubTop 공통 (%1개)").arg(res.subTops.size());
  }
  if (r.multi()) {
    return QString("포함: %1").arg(r.targets.join(QStringLiteral(", ")));
  }
  return r.subTop;
}

}  // namespace

QVariantMap ApbDemuxAppController::rowToVariant(int i) const {
  const apb_demux::Row& r = result_.rows.at(i);
  QVariantMap m;
  m.insert("index", i);
  m.insert("excelRow", r.excelRow);
  m.insert("subTop", r.subTop);
  m.insert("algorithm", r.algorithm);
  m.insert("base", r.baseOk ? r.baseHex() : r.baseText);
  m.insert("end", r.endOk ? r.endHex() : r.endText);
  m.insert("defineText", r.defineText());
  m.insert("ok", !r.hasError());
  m.insert("note", r.notes.join(QStringLiteral(" · ")));
  m.insert("common", r.common());
  m.insert("multi", r.multi());
  m.insert("scopeText", scopeTextFor(result_, r));
  m.insert("selected", i == selectedRow_);
  return m;
}

QString ApbDemuxAppController::shortenPath(const QString& path) const {
  QString native = QDir::toNativeSeparators(path);
  const QString home = QDir::toNativeSeparators(QDir::homePath());
  if (!home.isEmpty() && native.startsWith(home)) {
    native = QStringLiteral("~") + native.mid(home.size());
  }
  return native;
}

void ApbDemuxAppController::pushUi() {
  QVariantMap map;
  map.insert("hasFile", hasFile_);
  map.insert("fileName", fileName_);
  map.insert("inputPath", inputPath_);
  map.insert("rowCount", static_cast<int>(result_.rows.size()));
  map.insert("moduleCount", static_cast<int>(result_.modules.size()));
  map.insert("ok", result_.ok);
  map.insert("errorCount", result_.errorCount());
  map.insert("warningCount", result_.warningCount());
  map.insert("issueCount", static_cast<int>(result_.issues.size()));
  map.insert("errorText", fileErrorText_);
  map.insert("statusText", statusText_);
  map.insert("activeSubTop", activeSubTop_);
  QVariantList chips;
  QVariantMap all;
  all.insert("key", QString());
  all.insert("label", QStringLiteral("전체"));
  all.insert("count", static_cast<int>(result_.rows.size()));
  chips.append(all);
  QVariantMap top;
  top.insert("key", apb_demux::topDiagramKey());
  top.insert("label", apb_demux::topModuleName());
  int uniqueN = 0;
  for (const QString& sub : result_.subTops) {
    uniqueN += apb_demux::subrules::uniqueRows(result_, sub).size();
  }
  top.insert("count", uniqueN);
  chips.append(top);
  for (const QString& sub : result_.subTops) {
    QVariantMap c;
    c.insert("key", sub);
    c.insert("label", sub);
    c.insert("count", result_.slaveCount(sub));
    chips.append(c);
  }
  map.insert("chips", chips);
  QVariantList rows;
  for (int i : visibleRows(result_, filterSubTop_)) {
    rows.append(rowToVariant(i));
  }
  map.insert("rows", rows);
  QVariantList issues;
  for (const apb_demux::Issue& it : result_.issues) {
    QVariantMap m;
    m.insert("message", it.message);
    m.insert("text", it.toText());
    m.insert("row", it.row);
    m.insert("note", it.note);
    m.insert("error", it.error);
    issues.append(m);
  }
  map.insert("issues", issues);
  map.insert("savePath", shortenPath(saveDir_));
  map.insert("savePathFull", QDir::toNativeSeparators(saveDir_));
  map.insert("saveFolderUrl", QUrl::fromLocalFile(saveDir_).toString());
  map.insert("hasSaveDir", hasSaveDir_);
  map.insert("needFolder", needFolder_);
  map.insert("diagramUrl", diagramUrl_);
  map.insert("diagramKey", QString("%1|%2|%3")
                               .arg(diagramSerial_).arg(activeSubTop_)
                               .arg(selectedRow_));
  map.insert("diagramHas", !diagramSvg_.isEmpty());
  if (activeSubTop_ == apb_demux::topDiagramKey()) {
    map.insert("diagramTitle", apb_demux::topModuleName());
  } else {
    map.insert("diagramTitle", activeSubTop_.isEmpty()
                                   ? QStringLiteral("전체 SubTop")
                                   : QStringLiteral("apb_demux_") +
                                         activeSubTop_);
  }
  map.insert("templateSuggestedUrl", templateSuggestedUrl());
  ui_ = map;
  emit uiChanged();
}
