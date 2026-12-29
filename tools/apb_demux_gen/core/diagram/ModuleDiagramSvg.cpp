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
  out << textEl(270, 356, m.moduleName, tsize, kInk, "middle", true);
  out << textEl(270, 388, "else (미매핑)", 12.5, kMuted, "middle");
  out << textEl(270, 406, "PREADY_M=1, PRDATA_M=0,", 11.5, kMuted, "middle");
  out << textEl(270, 422, "PSLVERR_M=0", 11.5, kMuted, "middle");
  out << lineEl(184, 440, 356, 440, "#E2E8F0", 1.4);
  const QString labels[5] = {"PSEL_M", "PADDR_M[15:0]", "PREADY_M",
                             "PRDATA_M[31:0]", "PSLVERR_M"};
  const double ys[5] = {300, 356, 582, 640, 696};
  const bool isInput[5] = {true, true, false, false, false};
  for (int i = 0; i < 5; ++i) {
    out << textEl(112, ys[i] + 5, labels[i], 14.5, kLabel, "end");
    if (isInput[i]) {
      out << lineEl(122, ys[i], 155, ys[i], kPurple, 2.6);
      out << arrowEl(157, ys[i], 1.0, kPurple);
    } else {
      out << lineEl(126, ys[i], 155, ys[i], kTeal, 2.6);
      out << arrowEl(120, ys[i], -1.0, kTeal);
    }
  }
}

void appendLegend(QStringList& out) {
  out << lineEl(28, 826, 692, 826, "#E2E8F0", 1.2);
  out << lineEl(32, 838, 56, 838, kPurple, 2.4);
  out << arrowEl(62, 838, 1.0, kPurple);
  out << textEl(72, 842,
                "정방향(→): PSEL_M · PADDR_M[15:0]  →  PSEL_<ALG>",
                11.0, kLabel);
  out << lineEl(58, 856, 32, 856, kTeal, 2.4);
  out << arrowEl(28, 856, -1.0, kTeal);
  out << textEl(72, 860,
                "리턴(←): PREADY_<ALG> · PRDATA_<ALG> · PSLVERR_<ALG>  →  "
                "PREADY_M · PRDATA_M[31:0] · PSLVERR_M", 11.0, kLabel);
  out << textEl(72, 876,
                "Slave 리턴 라벨: PREADY/PRDATA/PSLVERR = "
                "PREADY_<ALG>/PRDATA_<ALG>/PSLVERR_<ALG>", 10.5, kTeal);
  out << textEl(72, 891, "else: PREADY_M=1, PRDATA_M=0, PSLVERR_M=0",
                10.5, kMuted);
}

}  // namespace

QString moduleSvg(const DiagramModel& m) {
  QStringList out;
  out << svgOpen(static_cast<int>(kCanvasW), static_cast<int>(kCanvasH));
  appendMaster(out, m);
  const int n = m.slaves.size();
  double gap = n <= 4 ? 44.0 : (n <= 6 ? 22.0 : 10.0);
  double boxH = qMin(150.0, (820.0 - qMax(0, n - 1) * gap) / qMax(1, n));
  if (boxH < 44.0 && n > 0) {
    gap = 8.0;
    boxH = (820.0 - (n - 1) * gap) / n;
  }
  const double total = n * boxH + qMax(0, n - 1) * gap;
  const double y0 = 40.0 + (820.0 - total) / 2.0;
  appendSlaveConnections(out, n, y0, boxH, gap, m.selectedIndex);
  appendSlaveBoxes(out, m, y0, boxH, gap);
  appendLegend(out);
  out << svgClose();
  return out.join(QLatin1Char('\n'));
}

}  // namespace dgdetail
}  // namespace apb_demux
