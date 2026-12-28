#include <cstdio>
#include "BlockDiagramInternal.h"

namespace vpe {
namespace bd {
namespace {
std::string trimNum(std::string s) {
  while (!s.empty() && s.back() == '0') { s.pop_back(); }
  if (!s.empty() && s.back() == '.') { s.pop_back(); }
  return s;
}
}  // namespace

std::string esc(const std::string& s) {
  std::string o;
  o.reserve(s.size() + 8);
  for (const char c : s) {
    if (c == '&') { o += "&amp;"; }
    else if (c == '<') { o += "&lt;"; }
    else if (c == '>') { o += "&gt;"; }
    else if (c == '"') { o += "&quot;"; }
    else if (c == '\'') { o += "&apos;"; }
    else if (static_cast<unsigned char>(c) >= 0x20) { o += c; }
  }
  return o;
}

std::string fmt(double v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "%.2f", v);
  return trimNum(buf);
}

std::string portLabel(const PortInfo& p) {
  if (!p.widthKnown || p.bitDepth <= 1) { return p.name; }
  return p.name + "[" + std::to_string(p.bitDepth - 1) + ":0]";
}

std::string pillText(const PortInfo& p) {
  if (p.topNetName.empty()) { return ""; }
  if (p.topType == "wire" || p.topType == "reg") {
    return p.connectedTo.empty() ? std::string("Top Net") : p.connectedTo;
  }
  if (p.topType == "input") { return "Top In"; }
  if (p.topType == "output") { return "Top Out"; }
  if (p.topType == "inout") { return "Top Inout"; }
  if (p.topType == "concat" || p.topType == "const") { return p.topNetName; }
  return "Top Net";
}

int sideOf(const PortInfo& p) {
  if (p.direction == "output") { return 1; }
  if (p.direction == "inout") { return 2; }
  return 0;
}

const char* arrowColor(int side) {
  if (side == 1) { return "#0F766E"; }
  if (side == 2) { return "#B45309"; }
  return "#2563EB";
}

const char* pillFill(int side) {
  if (side == 1) { return "#ECFDF5"; }
  if (side == 2) { return "#FFFBEB"; }
  return "#EFF6FF";
}

const char* pillStroke(int side) {
  if (side == 1) { return "#6EE7B7"; }
  if (side == 2) { return "#FCD34D"; }
  return "#93C5FD";
}

const char* pillInk(int side) {
  if (side == 1) { return "#047857"; }
  if (side == 2) { return "#B45309"; }
  return "#1D4ED8";
}

std::vector<const PortInfo*> portsOfSide(const ModuleInfo& m, int side) {
  std::vector<const PortInfo*> out;
  for (const PortInfo& p : m.ports) {
    if (sideOf(p) == side) { out.push_back(&p); }
  }
  return out;
}

}  // namespace bd
}  // namespace vpe
