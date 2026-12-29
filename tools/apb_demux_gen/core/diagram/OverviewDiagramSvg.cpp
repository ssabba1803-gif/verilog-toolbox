#include "diagram/DiagramInternal.h"
#include <QStringList>

namespace apb_demux {
namespace dgdetail {
namespace {

void appendCard(QStringList& out, const DiagramSubTop& st, double x,
                double y, double w, double h) {
  out << rectEl(x, y, w, h, 14, "#FFFFFF", "#CBD5E1", 1.8);
  out << textEl(x + 18, y + 34, st.moduleName, 17.0, kPurple, "start", true);
  out << textEl(x + w - 18, y + 34, QString("%1 slaves").arg(st.slaves.size()),
                12.0, kMuted, "end");
  out << lineEl(x + 18, y + 48, x + w - 18, y + 48, "#E2E8F0", 1.2);
  const int maxLines = static_cast<int>((h - 58.0) / 20.0);
  if (maxLines <= 0) { return; }
  const int n = st.slaves.size();
  const int show = n <= maxLines ? n : qMax(0, maxLines - 1);
  for (int k = 0; k < show; ++k) {
    const DiagramSlave& s = st.slaves.at(k);
    const QString line = QString("%1  %2").arg(s.algorithm, s.rangeText);
    out << textEl(x + 18, y + 70 + k * 20.0, line, 13.0, kLine);
  }
  if (show < n) {
    out << textEl(x + 18, y + 70 + show * 20.0,
                  QStringLiteral("… +%1 slaves").arg(n - show), 13.0,
                  kMuted);
  }
}

}  // namespace

QString overviewSvg(const DiagramModel& m) {
  QStringList out;
  out << svgOpen(720, 900);
  out << textEl(360, 42,
                QString("APB Demux — 전체 SubTop %1개").arg(m.subTops.size()),
                22.0, kInk, "middle", true);
  const int n = m.subTops.size();
  const int cols = n <= 2 ? 1 : (n <= 8 ? 2 : 3);
  const int rows = (n + cols - 1) / qMax(1, cols);
  const double marginX = 34.0;
  const double gap = 18.0;
  const double cardW = (720.0 - marginX * 2.0 - (cols - 1) * gap) / cols;
  const double areaTop = 66.0;
  const double areaH = 800.0;
  const double rawH = (areaH - (rows - 1) * gap) / qMax(1, rows);
  const double cardH = qMin(170.0, rawH);
  const double usedH = rows * cardH + (rows - 1) * gap;
  const double startY = areaTop + (areaH - usedH) / 2.0;
  for (int i = 0; i < n; ++i) {
    const int col = i % cols;
    const int row = i / cols;
    const double x = marginX + col * (cardW + gap);
    const double y = startY + row * (cardH + gap);
    appendCard(out, m.subTops.at(i), x, y, cardW, cardH);
  }
  out << svgClose();
  return out.join(QLatin1Char('\n'));
}

}  // namespace dgdetail
}  // namespace apb_demux
