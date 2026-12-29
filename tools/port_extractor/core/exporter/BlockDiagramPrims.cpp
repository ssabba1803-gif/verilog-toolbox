#include "BlockDiagramInternal.h"

namespace vpe {
namespace bd {

void text(std::string& o, double x, double y, const char* anchor, double fs,
          const char* color, bool bold, const std::string& s, double op) {
  o += "<text x=\"" + fmt(x) + "\" y=\"" + fmt(y) + "\" " +
       "font-family=\"Arial, Helvetica, sans-serif\" font-size=\"" + fmt(fs) +
       "\" fill=\"" + color + "\" text-anchor=\"" + anchor + "\"";
  if (bold) { o += " font-weight=\"700\""; }
  if (op < 0.999) { o += " fill-opacity=\"" + fmt(op) + "\""; }
  o += ">" + esc(s) + "</text>\n";
}

void arrowH(std::string& o, double x1, double x2, double cy, const char* c,
            double sw) {
  const double head = 7.5;
  o += "<line x1=\"" + fmt(x1) + "\" y1=\"" + fmt(cy) + "\" x2=\"" +
       fmt(x2 - head) + "\" y2=\"" + fmt(cy) + "\" stroke=\"" + c +
       "\" stroke-width=\"" + fmt(sw) + "\" stroke-linecap=\"round\"/>\n";
  o += "<polygon points=\"" + fmt(x2) + "," + fmt(cy) + " " +
       fmt(x2 - head) + "," + fmt(cy - 4.2) + " " + fmt(x2 - head) + "," +
       fmt(cy + 4.2) + "\" fill=\"" + c + "\"/>\n";
}

void arrowV(std::string& o, double x, double y1, double y2, const char* c,
            double sw) {
  const double head = 7.5;
  o += "<line x1=\"" + fmt(x) + "\" y1=\"" + fmt(y1 + head) + "\" x2=\"" +
       fmt(x) + "\" y2=\"" + fmt(y2 - head) + "\" stroke=\"" + c +
       "\" stroke-width=\"" + fmt(sw) + "\" stroke-linecap=\"round\"/>\n";
  o += "<polygon points=\"" + fmt(x) + "," + fmt(y1) + " " +
       fmt(x - 4.2) + "," + fmt(y1 + head) + " " + fmt(x + 4.2) + "," +
       fmt(y1 + head) + "\" fill=\"" + c + "\"/>\n";
  o += "<polygon points=\"" + fmt(x) + "," + fmt(y2) + " " +
       fmt(x - 4.2) + "," + fmt(y2 - head) + " " + fmt(x + 4.2) + "," +
       fmt(y2 - head) + "\" fill=\"" + c + "\"/>\n";
}

void pill(std::string& o, double x, double cy, double h, const std::string& t,
          int side, double fs, bool active) {
  const double r = h / 2.0;
  const char* stroke = active ? "#7C3AED" : pillStroke(side);
  const char* fill = active ? "#F5F3FF" : pillFill(side);
  const char* ink = active ? "#5B21B6" : pillInk(side);
  o += "<rect x=\"" + fmt(x) + "\" y=\"" + fmt(cy - r) + "\" width=\"" +
       fmt(kPillW) + "\" height=\"" + fmt(h) + "\" rx=\"" + fmt(r) +
       "\" fill=\"" + fill + "\" stroke=\"" + stroke +
       "\" stroke-width=\"" + (active ? "2" : "1") + "\"/>\n";
  text(o, x + kPillW / 2.0, cy + fs * 0.36, "middle", fs, ink,
       active, t);
}

}  // namespace bd
}  // namespace vpe
