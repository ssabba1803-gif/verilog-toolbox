#include <QClipboard>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QGuiApplication>
#include <QMimeData>
#include <QUrl>
#include "backend/TopAppController.h"

namespace {

QVariantList modulesToVariant(const top::DePselDiagram& dg) {
  QVariantList out;
  for (const top::DePselModule& m : dg.modules) {
    QVariantMap map;
    map.insert("instance", m.instance);
    map.insert("module", m.moduleName);
    map.insert("de", m.deCount);
    map.insert("apb", m.apbCount);
    map.insert("connected", m.connected);
    out.append(map);
  }
  return out;
}

}  // namespace

void TopAppController::writeDiagramSvg() {
  const QString svg = top::buildDePselSvg(topName_, diagram_, diagramSel_);
  if (svg == diagramSvg_) { return; }
  diagramSvg_ = svg;
  if (svg.isEmpty()) { diagramUrl_.clear(); return; }
  const QString dir = QDir::tempPath() +
      QStringLiteral("/verilog-toolbox-top-%1")
          .arg(QCoreApplication::applicationPid());
  QDir().mkpath(dir);
  diagramSerial_ += 1;
  const QString path = dir + QStringLiteral("/depsel_%1.svg")
      .arg(diagramSerial_);
  QFile f(path);
  const QByteArray data = svg.toUtf8();
  const bool ok = f.open(QIODevice::WriteOnly) &&
                  f.write(data) == data.size();
  f.close();
  if (!ok) { diagramUrl_.clear(); return; }
  if (!diagramFile_.isEmpty()) { QFile::remove(diagramFile_); }
  diagramFile_ = path;
  diagramUrl_ = QUrl::fromLocalFile(path).toString();
}

void TopAppController::rebuildDiagram() {
  diagram_ = top::buildDePselDiagram(last_.modules);
  writeDiagramSvg();
}

void TopAppController::toggleDiagramModule(const QString& instance) {
  if (diagramSel_ == instance) { diagramSel_.clear(); }
  else { diagramSel_ = instance; }
  pushUi();
}

void TopAppController::copyDiagramSvg() {
  if (diagramSvg_.isEmpty()) { return; }
  QClipboard* board = QGuiApplication::clipboard();
  if (board == nullptr) { return; }
  QMimeData* mime = new QMimeData();
  mime->setData(QStringLiteral("image/svg+xml"), diagramSvg_.toUtf8());
  mime->setText(diagramSvg_);
  board->setMimeData(mime);
  statusText_ = "연결도 SVG를 클립보드에 복사했습니다. PPT에서 붙여넣기"
      "(Ctrl+V) 후 [도형으로 변환]을 누르세요.";
  pushUi();
}

void TopAppController::fillDiagramUi(QVariantMap& map) const {
  map.insert("diagramUrl", diagramUrl_);
  map.insert("diagramKey", QString("%1|%2").arg(diagramSerial_)
                 .arg(diagramSel_));
  map.insert("diagramHas", !diagram_.empty());
  map.insert("diagramSelected", diagramSel_);
  map.insert("diagramDe", diagram_.deSignals);
  map.insert("diagramApb", diagram_.apbSignals);
  map.insert("diagramMulti", diagram_.multiCount);
  map.insert("diagramUnconn", diagram_.unconnCount);
  map.insert("diagramModules", modulesToVariant(diagram_));
}
