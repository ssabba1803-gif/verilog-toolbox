#include "backend/VpeFolderController.h"
#include <QDir>
#include <QElapsedTimer>
#include <QString>
#include <QVariantMap>
#include <string>
#include "exporter/BlockDiagram.h"

namespace {
bool samePath(const QString& a, const QString& b) {
  return QDir::cleanPath(a).compare(QDir::cleanPath(b),
                                    Qt::CaseInsensitive) == 0;
}

void findTopInstance(const vpe::FolderTopPlan& plan, const QString& path,
                     QString& instName, QString& wantMod) {
  for (const vpe::FolderTopInstance& inst : plan.instances) {
    if (!samePath(QString::fromStdString(inst.sourceFile), path)) { continue; }
    instName = QString::fromStdString(inst.instancePath);
    wantMod = QString::fromStdString(inst.moduleName);
    return;
  }
}
}  // namespace

QVariantMap VpeFolderController::buildPreview(const Item& it) {
  if (!it.recognized || it.topRole == "top") { return QVariantMap(); }
  QString instName;
  QString wantMod;
  if (it.topRole == "matched") {
    findTopInstance(topPlan_, it.path, instName, wantMod);
  }
  const vpe::FolderModulePorts* best = nullptr;
  for (const vpe::FolderModulePorts& mp : topPlan_.modulePorts) {
    if (!samePath(QString::fromStdString(mp.file), it.path)) { continue; }
    const QString mod = QString::fromStdString(mp.moduleName);
    if (!wantMod.isEmpty() && mod == wantMod) { best = &mp; break; }
    if (best == nullptr) { best = &mp; }
    if (wantMod.isEmpty() && mp.topLevel) { best = &mp; }
  }
  if (best == nullptr) { return QVariantMap(); }
  const QString mod = QString::fromStdString(best->moduleName);
  const QString key = it.path + "|" + mod + "|" + instName;
  int in = 0;
  int out = 0;
  int io = 0;
  for (const vpe::PortInfo& p : best->ports) {
    if (p.direction == "output") { ++out; }
    else if (p.direction == "inout") { ++io; }
    else { ++in; }
  }
  QString url = pv_.svgCache.value(key);
  double ms = 0.0;
  const bool cached = !url.isEmpty();
  if (!cached) {
    QElapsedTimer t;
    t.start();
    vpe::ModuleInfo m;
    m.name = best->moduleName;
    m.sourceFile = best->file;
    m.ports = best->ports;
    const std::string svg =
        vpe::buildBlockDiagramSvg(m, instName.toStdString());
    ms = static_cast<double>(t.nsecsElapsed()) / 1e6;
    pv_.serial += 1;
    url = writeFolderBlockSvg(QString::fromStdString(svg), pv_.serial);
    cacheFolderSvg(pv_, key, url);
  }
  QVariantMap m;
  m.insert("hasPreview", true);
  m.insert("moduleName", mod);
  m.insert("inst", instName);
  m.insert("blockModule", mod);
  m.insert("blockInst", instName);
  m.insert("relPath", it.relPath);
  m.insert("blockUrl", url);
  m.insert("blockStats", folderBlockStats(in, out, io, ms, cached));
  m.insert("blockCached", cached);
  m.insert("ports", folderPortRows(best->ports));
  return m;
}
