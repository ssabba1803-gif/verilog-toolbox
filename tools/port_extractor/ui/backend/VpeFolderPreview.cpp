#include "VpeFolderPreview.h"
#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QStringList>
#include <QVariantList>
#include <QUrl>
#include "exporter/BlockDiagram.h"
#include "exporter/PortsTable.h"

namespace {
const int kCacheCap = 64;

QString bitText(const vpe::PortInfo& p) {
  return QString::fromStdString(vpe::bitDepthText(p));
}
}  // namespace

void VpeFolderPreviewState::reset() {
  selectedIndex = -1;
  preview.clear();
  svgCache.clear();
  order.clear();
}

QVariantList folderPortRows(const std::vector<vpe::PortInfo>& ports) {
  QVariantList rows;
  for (const vpe::PortInfo& p : ports) {
    QVariantMap r;
    r.insert("direction", QString::fromStdString(p.direction));
    r.insert("bitDepth", bitText(p));
    r.insert("name", QString::fromStdString(p.name));
    r.insert("topNet", QString::fromStdString(p.topNetName));
    r.insert("topType", QString::fromStdString(p.topType));
    r.insert("connectedTo", QString::fromStdString(p.connectedTo));
    r.insert("checkNote", QString::fromStdString(p.checkNote));
    rows.append(r);
  }
  return rows;
}

QString folderBlockStats(int in, int out, int io, double ms, bool cached) {
  const QString t = cached ? QStringLiteral("캐시")
                           : QStringLiteral("%1 ms").arg(ms, 0, 'f', 2);
  return QStringLiteral("%1 · in %2 · out %3 · io %4")
      .arg(t).arg(in).arg(out).arg(io);
}

QString writeFolderBlockSvg(const QString& svg, int serial) {
  const QString dir =
      QDir::tempPath() + QStringLiteral("/verilog-toolbox-vpe-%1")
          .arg(QCoreApplication::applicationPid());
  QDir().mkpath(dir);
  const QString path =
      dir + QStringLiteral("/folder_block_%1.svg").arg(serial);
  QFile f(path);
  const QByteArray data = svg.toUtf8();
  const bool ok = f.open(QIODevice::WriteOnly) && f.write(data) == data.size();
  f.close();
  return ok ? QUrl::fromLocalFile(path).toString() : QString();
}

void cacheFolderSvg(VpeFolderPreviewState& pv, const QString& key,
                    const QString& url) {
  if (pv.svgCache.contains(key)) { return; }
  pv.svgCache.insert(key, url);
  pv.order.append(key);
  while (pv.order.size() > kCacheCap) {
    pv.svgCache.remove(pv.order.takeFirst());
  }
}
