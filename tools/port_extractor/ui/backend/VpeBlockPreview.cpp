#include "VpeBlockPreview.h"
#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QUrl>
#include "exporter/BlockDiagram.h"

namespace {
void countDirs(const vpe::ModuleInfo& m, int& in, int& out, int& io) {
  for (const vpe::PortInfo& p : m.ports) {
    if (p.direction == "output") { ++out; }
    else if (p.direction == "inout") { ++io; }
    else { ++in; }
  }
}
}  // namespace

void VpeBlockPreview::update(const vpe::ModuleInfo& module,
                             const QString& instanceName) {
  QElapsedTimer t;
  t.start();
  module_ = module;
  hasModule_ = true;
  inst_ = instanceName;
  moduleName_ = QString::fromStdString(module.name);
  active_ = -1;
  rebuild();
  const double ms = static_cast<double>(t.nsecsElapsed()) / 1e6;
  int in = 0;
  int out = 0;
  int io = 0;
  countDirs(module, in, out, io);
  stats_ = QStringLiteral("%1 ms · in %2 · out %3 · io %4")
               .arg(ms, 0, 'f', 2).arg(in).arg(out).arg(io);
}

void VpeBlockPreview::setActivePort(int index) {
  if (index < 0 || index >= static_cast<int>(module_.ports.size())) {
    index = -1;
  }
  if (index == active_) { return; }
  active_ = index;
  rebuild();
}

void VpeBlockPreview::rebuild() {
  if (!hasModule_) { clear(); return; }
  vpe::BlockDiagramOptions opt;
  opt.activePort = active_;
  opt.showWarnings = true;
  svg_ = QString::fromStdString(
      vpe::buildBlockDiagramSvg(module_, inst_.toStdString(), opt));
  if (writeSvg(svg_)) { return; }
  url_.clear();
}

bool VpeBlockPreview::writeSvg(const QString& svg) {
  const QString dir =
      QDir::tempPath() + QStringLiteral("/verilog-toolbox-vpe-%1")
          .arg(QCoreApplication::applicationPid());
  QDir().mkpath(dir);
  serial_ += 1;
  const QString path = dir + QStringLiteral("/block_%1.svg").arg(serial_);
  QFile f(path);
  const QByteArray data = svg.toUtf8();
  const bool ok = f.open(QIODevice::WriteOnly) &&
                  f.write(data) == data.size();
  f.close();
  if (!ok) { return false; }
  if (!lastPath_.isEmpty()) { QFile::remove(lastPath_); }
  lastPath_ = path;
  url_ = QUrl::fromLocalFile(path).toString();
  return true;
}
