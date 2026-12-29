#include "SourceSnippet.h"
#include <QFile>
#include <QStringList>
#include <QVariantList>
#include <algorithm>
#include "PortCheckLabel.h"

namespace {
QString decodeSource(const QByteArray& data) {
  const QString utf = QString::fromUtf8(data);
  if (utf.contains(QChar(0xFFFD))) { return QString::fromLocal8Bit(data); }
  return utf;
}
}  // namespace

QVariantMap buildCheckSnippet(const vpe::PortInfo& p) {
  QVariantMap out;
  out.insert("ok", false);
  const vpe::TopCheckInfo& c = p.checkInfo;
  if (c.line <= 0) {
    out.insert("error", QStringLiteral("표시할 소스 위치가 없습니다."));
    return out;
  }
  QFile f(QString::fromStdString(c.file));
  if (!f.open(QIODevice::ReadOnly)) {
    out.insert("error", QStringLiteral("소스 파일을 열 수 없습니다."));
    out.insert("fileBase", QString::fromStdString(c.fileBase));
    return out;
  }
  QStringList all = decodeSource(f.readAll()).split('\n');
  if (!all.isEmpty() && all.last().isEmpty()) { all.removeLast(); }
  int last = c.endLine > c.line ? c.endLine : c.line;
  if (last - c.line > 30) { last = c.line + 30; }
  const int start = std::max(1, c.line - 4);
  const int end = std::min(static_cast<int>(all.size()), last + 4);
  QVariantList lines;
  int firstHit = -1;
  for (int n = start; n <= end; ++n) {
    QString line = all.at(n - 1);
    line.remove('\r');
    const bool hit = n >= c.line && n <= last;
    QVariantMap row;
    row.insert("no", n);
    row.insert("text", line);
    row.insert("hit", hit);
    if (hit && firstHit < 0) { firstHit = static_cast<int>(lines.size()); }
    lines << row;
  }
  out.insert("ok", true);
  out.insert("fileBase", QString::fromStdString(c.fileBase));
  out.insert("start", start);
  out.insert("end", end);
  out.insert("firstHit", firstHit < 0 ? 0 : firstHit);
  out.insert("lines", lines);
  out.insert("title", portCheckLabel(p));
  return out;
}
