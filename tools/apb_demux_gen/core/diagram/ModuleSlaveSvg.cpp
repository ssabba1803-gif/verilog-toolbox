#include "diagram/DiagramInternal.h"
#include <QStringList>

namespace apb_demux {
namespace dgdetail {
namespace {

const double kDemuxRight = 382.0;
const double kSlaveLeft = 470.0;
const double kTipR = 469.0;
const double kTipL = 383.0;
const double kMinY = 243.0;
const double kMaxY = 716.0;
const double kFwdSpine = 410.0;
const double kRetSpine = 438.0;
const double kFwdBusY = 480.0;
const double kRetBusY = 520.0;
const QString kReturnLabel = QStringLiteral("PREADY/PRDATA/PSLVERR");

QString polyEl(const QString& pts, const QString& stroke, double sw) {
  return QString("<polyline points=\"%1\" fill=\"none\" stroke=\"%2\" "
                 "stroke-width=\"%3\" stroke-linejoin=\"round\"/>")
      .arg(pts, stroke, num(sw));
}

bool inBoxRange(double y) { return y >= kMinY && y <= kMaxY; }

void drawForward(QStringList& out, double y, double sw, double asc) {
  if (inBoxRange(y)) {
    out << lineEl(kDemuxRight, y, 466, y, kPurple, sw);
  } else {
    const QString pts = QString("%1,%2 %3,%2 %3,%4 466,%4")
                            .arg(num(kDemuxRight), num(kFwdBusY),
                                 num(kFwdSpine), num(y));
    out << polyEl(pts, kPurple, sw);
  }
  out << arrowEl(kTipR, y, 1.0, kPurple, asc);
}

void drawReturn(QStringList& out, double y, double sw, double asc) {
  if (inBoxRange(y)) {
    out << lineEl(kSlaveLeft, y, 395, y, kTeal, sw);
  } else {
    const QString pts = QString("%1,%2 %3,%2 %3,%4 395,%4")
                            .arg(num(kSlaveLeft), num(y), num(kRetSpine),
                                 num(kRetBusY));
    out << polyEl(pts, kTeal, sw);
  }
  const double tipY = inBoxRange(y) ? y : kRetBusY;
  out << arrowEl(kTipL, tipY, -1.0, kTeal, asc);
}

void appendSlaveText(QStringList& out, const DiagramSlave& s, double top,
                     double boxH, bool sel) {
  const QString titleColor = sel ? QString(kPurple) : QString(kInk);
  if (boxH >= 110.0) {
    out << textEl(488, top + boxH * 0.25, s.algorithm, 20.0, titleColor,
                  "start", true);
    out << textEl(488, top + boxH * 0.47, s.rangeText, 14.0, kMuted);
    out << textEl(488, top + boxH * 0.69, s.pselPort, 14.0, kPurple);
    out << textEl(488, top + boxH * 0.89, kReturnLabel, 11.5, kTeal);
    return;
  }
  if (boxH >= 72.0) {
    out << textEl(488, top + boxH * 0.26, s.algorithm, 17.0, titleColor,
                  "start", true);
    out << textEl(488, top + boxH * 0.50, s.rangeText, 12.5, kMuted);
    out << textEl(488, top + boxH * 0.72, s.pselPort, 12.5, kPurple);
    out << textEl(488, top + boxH * 0.91, kReturnLabel, 10.0, kTeal);
    return;
  }
  if (boxH >= 50.0) {
    out << textEl(488, top + boxH * 0.40, s.algorithm, 14.0, titleColor,
                  "start", true);
    out << textEl(488, top + boxH * 0.82, s.rangeText, 11.0, kMuted);
    return;
  }
  out << textEl(488, top + boxH * 0.64, s.algorithm, 12.0, titleColor,
                "start", true);
}

}  // namespace

void appendSlaveConnections(QStringList& out, int n, double y0, double boxH,
                            double gap, int highlight) {
  const double off = qMin(12.0, boxH * 0.18);
  for (int i = 0; i < n; ++i) {
    const double cy = y0 + i * (boxH + gap) + boxH / 2.0;
    drawForward(out, cy - off, 2.2, 1.0);
    drawReturn(out, cy + off, 2.2, 1.0);
  }
  if (highlight < 0 || highlight >= n) { return; }
  const double cy = y0 + highlight * (boxH + gap) + boxH / 2.0;
  drawForward(out, cy - off, 4.0, 1.35);
  drawReturn(out, cy + off, 4.0, 1.35);
}

void appendSlaveBoxes(QStringList& out, const DiagramModel& m, double y0,
                      double boxH, double gap) {
  for (int pass = 0; pass < 2; ++pass) {
    for (int i = 0; i < m.slaves.size(); ++i) {
      const bool sel = i == m.selectedIndex;
      if ((pass == 1) != sel) { continue; }
      const double top = y0 + i * (boxH + gap);
      const QString fill = sel ? QStringLiteral("#F5F3FF")
                               : QStringLiteral("#FFFFFF");
      const QString stroke = sel ? QString(kPurple)
                                 : QStringLiteral("#94A3B8");
      out << rectEl(kSlaveLeft, top, 222, boxH, 14, fill, stroke,
                    sel ? 3.0 : 1.8);
      appendSlaveText(out, m.slaves.at(i), top, boxH, sel);
    }
  }
}

}  // namespace dgdetail
}  // namespace apb_demux
