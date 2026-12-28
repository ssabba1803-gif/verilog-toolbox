#include "backend/StAppController.h"
#include <QFileInfo>
#include <QVariantList>
#include "tracer/CodeSignalIndex.h"

QVariantMap codeViewMap(const sig::CodeView& view, const QString& rel,
                        double ms, bool fileCut, qint64 bytes) {
  QVariantList lines;
  int tokens = 0;
  for (const sig::CodeLine& line : view.lines) {
    QVariantList segs;
    for (const sig::CodeSeg& seg : line.segs) {
      QVariantMap s;
      s.insert("t", QString::fromStdString(seg.text));
      s.insert("s", QString::fromStdString(seg.signal));
      if (!seg.signal.empty()) { ++tokens; }
      segs.append(s);
    }
    QVariantMap l;
    l.insert("n", line.number);
    l.insert("t", line.truncated);
    l.insert("segs", segs);
    lines.append(l);
  }
  QVariantMap m;
  m.insert("relPath", rel);
  m.insert("name", QFileInfo(rel).fileName());
  m.insert("lines", lines);
  m.insert("totalLines", view.totalLines);
  m.insert("shownLines", static_cast<int>(view.lines.size()));
  m.insert("truncated", view.truncated);
  m.insert("fileTruncated", fileCut);
  m.insert("bytes", bytes);
  m.insert("signalTokens", tokens);
  m.insert("elapsedMs", ms);
  m.insert("cached", false);
  return m;
}
