#include <algorithm>
#include "BlockDiagramInternal.h"

namespace vpe {
namespace bd {
namespace {
std::string countsText(const ModuleInfo& m) {
  int in = 0;
  int out = 0;
  int io = 0;
  for (const PortInfo& p : m.ports) {
    const int s = sideOf(p);
    if (s == 1) { ++out; }
    else if (s == 2) { ++io; }
    else { ++in; }
  }
  return "in " + std::to_string(in) + " \xC2\xB7 out " +
         std::to_string(out) + " \xC2\xB7 io " + std::to_string(io);
}
}  // namespace

void appendHeader(std::string& o, const ModuleInfo& m,
                  const std::string& inst) {
  o += "<rect x=\"0\" y=\"0\" width=\"720\" height=\"540\" rx=\"14\" "
       "fill=\"#FFFFFF\"/>\n";
  o += "<rect x=\"0\" y=\"0\" width=\"720\" height=\"64\" rx=\"14\" "
       "fill=\"#8B5CF6\"/>\n";
  o += "<rect x=\"0\" y=\"34\" width=\"720\" height=\"30\" "
       "fill=\"#8B5CF6\"/>\n";
  const double len = static_cast<double>(m.name.size());
  const double fs = std::max(12.0, std::min(22.0, 22.0 - (len - 26.0)));
  text(o, 24, 40.5, "start", fs, "#FFFFFF", true, m.name);
  text(o, 696, inst.empty() ? 38.0 : 48.0, "end", 11.5, "#FFFFFF", false,
       countsText(m), 0.92);
  if (!inst.empty()) {
    text(o, 696, 24, "end", 10.5, "#FFFFFF", false, "inst: " + inst, 0.8);
  }
}

void appendBox(std::string& o, const ModuleInfo& m) {
  o += "<rect x=\"240\" y=\"96\" width=\"240\" height=\"300\" rx=\"12\" "
       "fill=\"#F5F3FF\" stroke=\"#8B5CF6\" stroke-width=\"2.5\"/>\n";
  if (m.ports.empty()) {
    text(o, 360, 252, "middle", 13, "#64748B", false, "No ports");
  }
}

}  // namespace bd
}  // namespace vpe
