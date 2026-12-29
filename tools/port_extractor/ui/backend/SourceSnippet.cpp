#include "SourceSnippet.h"
#include <QByteArray>
#include <QFile>
#include <QStringList>
#include <QVariantList>
#include <algorithm>
#include "PortCheckLabel.h"
#include "reader/Cp949Codec.h"

namespace {
constexpr int kContext = 4;
constexpr int kMaxSpan = 30;
constexpr int kChunkBytes = 8192;
constexpr qint64 kMaxScanBytes = 32LL * 1024 * 1024;
constexpr int kMaxLineBytes = 4096;

QString decodeLine(QByteArray raw, bool truncated) {
  if (raw.endsWith('\r')) { raw.chop(1); }
  const QString utf = QString::fromUtf8(raw);
  QString text = utf;
  if (utf.contains(QChar(0xFFFD))) {
    const std::string cp = vpe::cp949ToUtf8(raw.toStdString());
    text = QString::fromUtf8(cp.data(), static_cast<int>(cp.size()));
  }
  if (truncated) { text += QStringLiteral(" …"); }
  return text;
}

struct Window {
  QVector<QString> lines;
  int total = 0;
  bool scanCapped = false;
};

struct ScanState {
  int start = 1;
  int stop = 0;
  int lineNo = 1;
  QByteArray cur;
  bool truncated = false;
  Window w;
};

void feedNewline(ScanState& s) {
  if (s.lineNo >= s.start) {
    s.w.lines << decodeLine(s.cur, s.truncated);
  }
  s.w.total = s.lineNo;
  ++s.lineNo;
  s.cur.clear();
  s.truncated = false;
}

void feedChar(char ch, ScanState& s) {
  if (ch == '\n') { feedNewline(s); return; }
  if (s.lineNo < s.start) { return; }
  if (s.cur.size() < kMaxLineBytes) { s.cur.push_back(ch); return; }
  s.truncated = true;
}

// 목표 줄 부근만 스트리밍으로 읽는다(전체 readAll 금지).
Window readWindow(QFile& f, int start, int stop) {
  ScanState s;
  s.start = start;
  s.stop = stop;
  qint64 scanned = 0;
  while (scanned < kMaxScanBytes) {
    const QByteArray chunk = f.read(kChunkBytes);
    if (chunk.isEmpty()) { break; }
    scanned += chunk.size();
    for (char ch : chunk) {
      feedChar(ch, s);
      if (s.lineNo > stop) { return s.w; }
    }
  }
  if (scanned >= kMaxScanBytes && s.lineNo <= stop) { s.w.scanCapped = true; }
  if (s.cur.isEmpty() || s.lineNo < start || s.lineNo > stop) {
    return s.w;
  }
  s.w.lines << decodeLine(s.cur, s.truncated);
  s.w.total = s.lineNo;
  return s.w;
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
  int last = c.endLine > c.line ? c.endLine : c.line;
  if (last - c.line > kMaxSpan) { last = c.line + kMaxSpan; }
  const int start = std::max(1, c.line - kContext);
  const int stop = last + kContext;
  const Window w = readWindow(f, start, stop);
  if (w.scanCapped) {
    out.insert("error", QStringLiteral(
        "소스 파일이 너무 커서 해당 줄을 찾지 못했습니다."));
    out.insert("fileBase", QString::fromStdString(c.fileBase));
    return out;
  }
  const int end = std::min(w.total, stop);
  QVariantList lines;
  int firstHit = -1;
  for (int n = start; n <= end; ++n) {
    const bool hit = n >= c.line && n <= last;
    QVariantMap row;
    row.insert("no", n);
    row.insert("text", w.lines.value(n - start));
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
