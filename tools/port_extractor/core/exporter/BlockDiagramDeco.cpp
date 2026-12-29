#include <string>
#include "BlockDiagramInternal.h"

namespace vpe {
namespace bd {

const PortInfo* activeOf(const ModuleInfo& m, const BlockDiagramOptions& opt) {
  if (opt.activePort < 0 ||
      opt.activePort >= static_cast<int>(m.ports.size())) {
    return nullptr;
  }
  return &m.ports[static_cast<size_t>(opt.activePort)];
}

bool isBus(const PortInfo& p) { return p.widthKnown && p.bitDepth > 1; }

bool hasIssue(const PortInfo& p) {
  return !p.checkNote.empty() || !p.warning.empty() || !p.widthKnown;
}

std::string busLabel(const PortInfo& p) {
  if (!isBus(p)) { return ""; }
  return "[" + std::to_string(p.bitDepth - 1) + ":0]";
}

std::string cutText(const std::string& s, size_t n) {
  if (s.size() <= n) { return s; }
  return s.substr(0, n) + "\xE2\x80\xA6";
}

void haloH(std::string& o, double x1, double x2, double cy, double w) {
  o += "<line x1=\"" + fmt(x1) + "\" y1=\"" + fmt(cy) + "\" x2=\"" +
       fmt(x2) + "\" y2=\"" + fmt(cy) +
       "\" stroke=\"#DDD6FE\" stroke-width=\"" + fmt(w) +
       "\" stroke-linecap=\"round\" stroke-opacity=\"0.9\"/>\n";
}

void haloV(std::string& o, double x, double y1, double y2, double w) {
  o += "<line x1=\"" + fmt(x) + "\" y1=\"" + fmt(y1) + "\" x2=\"" +
       fmt(x) + "\" y2=\"" + fmt(y2) +
       "\" stroke=\"#DDD6FE\" stroke-width=\"" + fmt(w) +
       "\" stroke-linecap=\"round\" stroke-opacity=\"0.9\"/>\n";
}

void slashH(std::string& o, double x, double cy, const char* c) {
  o += "<line x1=\"" + fmt(x - 4.0) + "\" y1=\"" + fmt(cy + 5.0) +
       "\" x2=\"" + fmt(x + 4.0) + "\" y2=\"" + fmt(cy - 5.0) +
       "\" stroke=\"" + c + "\" stroke-width=\"1.6\"/>\n";
}

void slashV(std::string& o, double x, double y, const char* c) {
  o += "<line x1=\"" + fmt(x - 4.0) + "\" y1=\"" + fmt(y + 4.0) +
       "\" x2=\"" + fmt(x + 4.0) + "\" y2=\"" + fmt(y - 4.0) +
       "\" stroke=\"" + c + "\" stroke-width=\"1.6\"/>\n";
}

void warnBadge(std::string& o, double x, double cy) {
  o += "<circle cx=\"" + fmt(x) + "\" cy=\"" + fmt(cy) +
       "\" r=\"6.5\" fill=\"#D97706\" stroke=\"#FFFFFF\" "
       "stroke-width=\"1.2\"/>\n";
  text(o, x, cy + 2.8, "middle", 8.5, "#FFFFFF", true, "!");
}

}  // namespace bd
}  // namespace vpe
