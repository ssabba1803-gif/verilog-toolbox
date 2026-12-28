#include "VpeBlockPreview.h"
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QUrl>
#include "ClipboardCopier.h"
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
  const std::string svg =
      vpe::buildBlockDiagramSvg(module, instanceName.toStdString());
  const double ms = static_cast<double>(t.nsecsElapsed()) / 1e6;
  svg_ = QString::fromStdString(svg);
  module_ = QString::fromStdString(module.name);
  inst_ = instanceName;
  int in = 0;
  int out = 0;
  int io = 0;
  countDirs(module, in, out, io);
  stats_ = QStringLiteral("%1 ms · in %2 · out %3 · io %4")
               .arg(ms, 0, 'f', 2).arg(in).arg(out).arg(io);
  const QString dir =
      QDir::tempPath() + QStringLiteral("/verilog-toolbox-vpe");
  QDir().mkpath(dir);
  serial_ += 1;
  const QString path = dir + QStringLiteral("/block_%1.svg").arg(serial_);
  QFile f(path);
  const QByteArray data = svg_.toUtf8();
  const bool ok = f.open(QIODevice::WriteOnly) && f.write(data) == data.size();
  f.close();
  if (!ok) { url_.clear(); return; }
  if (!lastPath_.isEmpty()) { QFile::remove(lastPath_); }
  lastPath_ = path;
  url_ = QUrl::fromLocalFile(path).toString();
}

void VpeBlockPreview::clear() {
  svg_.clear();
  url_.clear();
  stats_.clear();
  inst_.clear();
  module_.clear();
}

QVariantMap VpeBlockPreview::ui() const {
  QVariantMap m;
  m.insert("blockUrl", url_);
  m.insert("blockStats", stats_);
  m.insert("blockInst", inst_);
  m.insert("blockModule", module_);
  return m;
}

bool VpeBlockPreview::copySvg(QString& note) const {
  if (svg_.isEmpty()) { return false; }
  ClipboardCopier::copySvg(svg_);
  note = QStringLiteral(
      "PPT 도형 복사: 벡터 SVG를 클립보드에 복사했습니다. PowerPoint에서 "
      "붙여넣기(Ctrl+V) 후 [도형으로 변환]을 누르면 개별 도형으로 편집됩니다.");
  return true;
}
