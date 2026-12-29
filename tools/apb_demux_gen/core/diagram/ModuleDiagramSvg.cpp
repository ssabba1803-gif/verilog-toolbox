#include "diagram/DiagramInternal.h"
#include <QStringList>

namespace apb_demux {
namespace dgdetail {
namespace {

const double kCanvasW = 720.0;
const double kCanvasH = 900.0;

void appendMaster(QStringList& out, const DiagramModel& m) {
  out << rectEl(158, 240, 224, 480, 16, "#FFFFFF", "#1E293B", 2.2);
  const double tsize = m.moduleName.size() > 14 ? 16.5 : 20.0;
  out << textEl(270, 366, m.moduleName, tsize, kInk, "middle", true);
  out << textEl(270, 402, "else: PSLVERR = 0", 14.0, kMuted, "middle");
  out << lineEl(184, 428, 356, 428, "#E2E8F0", 1.4);
  const QString labels[5] = {"M_PSEL", "M_PADDR[15:0]", "M_PREADY",
                             "M_PRDATA[31:0]", "M_PSLVERR"};
  const double ys[5] = {300, 356, 582, 640, 696};
  const bool isInput[5] = {true, true, false, false, false};
  for (int i = 0; i < 5; ++i) {
    out << textEl(112, ys[i] + 5, labels[i], 14.5, kLabel, "end");
    if (isInput[i]) {
      out << lineEl(122, ys[i], 155, ys[i], kBlue, 2.4);
      out << arrowEl(156, ys[i], 1.0, kBlue);
    } else {
      out << lineEl(126, ys[i], 155, ys[i], kOrange, 2.4);
      out << arrowEl(120, ys[i], -1.0, kOrange);
    }
  }
}

void appendSlaveText(QStringList& out, const DiagramSlave& s, double top,
                     double boxH, bool sel) {
  const QString titleColor = sel ? QString(kPurple) : QString(kInk);
  if (boxH >= 110.0) {
    out << textEl(488, top + boxH * 0.27, s.algorithm, 20.0, titleColor,
                  "start", true);
    out << textEl(488, top + boxH * 0.48, s.rangeText, 14.0, kMuted);
    out << textEl(488, top + boxH * 0.71, s.pselPort, 14.0, kBlue);
    out << textEl(488, top + boxH * 0.90, "PREADY · PRDATA · PSLVERR",
                  11.5, kOrange);
    return;
  }
  if (boxH >= 72.0) {
    out << textEl(488, top + boxH * 0.30, s.algorithm, 17.0, titleColor,
                  "start", true);
    out << textEl(488, top + boxH * 0.58, s.rangeText, 12.5, kMuted);
    out << textEl(488, top + boxH * 0.86, s.pselPort, 12.5, kBlue);
    return;
  }
  if (boxH >= 50.0) {
    out << textEl(488, top + boxH * 0.42, s.algorithm, 14.0, titleColor,
                  "start", true);
    out << textEl(488, top + boxH * 0.84, s.rangeText, 11.0, kMuted);
    return;
  }
  out << textEl(488, top + boxH * 0.64, s.algorithm, 12.0, titleColor,
                "start", true);
}

}  // namespace

QString moduleSvg(const DiagramModel& m) {
  QStringList out;
  out << svgOpen(static_cast<int>(kCanvasW), static_cast<int>(kCanvasH));
  appendMaster(out, m);
  const int n = m.slaves.size();
  double gap = n <= 4 ? 44.0 : (n <= 6 ? 22.0 : 10.0);
  double boxH = qMin(160.0, (820.0 - qMax(0, n - 1) * gap) / qMax(1, n));
  if (boxH < 44.0 && n > 0) {
    gap = 8.0;
    boxH = (820.0 - (n - 1) * gap) / n;
  }
  const double total = n * boxH + qMax(0, n - 1) * gap;
  const double y0 = 40.0 + (820.0 - total) / 2.0;
  for (int pass = 0; pass < 2; ++pass) {
    for (int i = 0; i < n; ++i) {
      const bool sel = i == m.selectedIndex;
      if ((pass == 1) != sel) { continue; }
      const double cy = y0 + i * (boxH + gap) + boxH / 2.0;
      const QString stroke = sel ? QString(kPurple) : QString(kSlate);
      const double sw = sel ? 4.0 : 2.0;
      out << QString("<polyline points=\"382,480 426,480 426,%1 468,%1\" "
                     "fill=\"none\" stroke=\"%2\" stroke-width=\"%3\" "
                     "stroke-linejoin=\"round\"/>")
                   .arg(num(cy), stroke, num(sw));
      out << arrowEl(469, cy, 1.0, stroke);
    }
  }
  for (int i = 0; i < n; ++i) {
    const bool sel = i == m.selectedIndex;
    const double top = y0 + i * (boxH + gap);
    const QString fill = sel ? QStringLiteral("#F5F3FF")
                             : QStringLiteral("#FFFFFF");
    const QString stroke = sel ? QString(kPurple)
                               : QStringLiteral("#94A3B8");
    out << rectEl(470, top, 222, boxH, 14, fill, stroke, sel ? 3.0 : 1.8);
    appendSlaveText(out, m.slaves.at(i), top, boxH, sel);
  }
  out << svgClose();
  return out.join(QLatin1Char('\n'));
}

}  // namespace dgdetail
}  // namespace apb_demux
