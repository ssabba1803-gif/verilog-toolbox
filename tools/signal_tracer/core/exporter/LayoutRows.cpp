#include "LayoutInternal.h"
#include "Theme.h"

namespace sig {

std::string signalTitle(const TraceResult& r) {
  if (r.sliceText.empty()) { return r.signal; }
  return r.signal + " " + r.sliceText;
}

std::string subtitleText(const TraceResult& r) {
  std::string s = "Top: " + r.topName;
  if (!r.found) { return s + " · 신호를 찾지 못함"; }
  s += " · Driver " + std::to_string(r.drivers.size()) + "개";
  s += " · Load " + std::to_string(r.loads.size()) + "개";
  if (!r.topOuts.empty()) {
    s += " · Top Out " + std::to_string(r.topOuts.size()) + "개";
  }
  if (!r.topIns.empty()) {
    s += " · Top In " + std::to_string(r.topIns.size()) + "개";
  }
  if (r.wires.size() > 1) {
    s += " · 경유 wire " + std::to_string(r.wires.size()) + "개";
  }
  return s + " · 총 폭: " + std::to_string(r.width) + "-bit";
}

std::string roleTag(const TraceNode& n) {
  if (n.role == TraceRole::Driver) { return "DRIVER"; }
  if (n.role == TraceRole::TopIn) { return "TOP IN"; }
  if (n.role == TraceRole::TopOut) { return "TOP OUT"; }
  return "LOAD";
}

std::string nodeColor(const TraceNode& n) {
  if (n.role == TraceRole::Driver || n.role == TraceRole::TopIn) {
    return theme::kDriver;
  }
  if (n.role == TraceRole::TopOut) { return theme::kLgRed; }
  return n.fullBus ? theme::kLoad : theme::kAmber;
}

std::string nodeFill(const TraceNode& n) {
  if (n.role == TraceRole::Driver || n.role == TraceRole::TopIn) {
    return theme::kDriverFill;
  }
  if (n.role == TraceRole::TopOut) { return theme::kWhite; }
  return n.fullBus ? theme::kLoadFill : theme::kAmberFill;
}

std::string leafName(const std::string& path) {
  size_t p = path.rfind('.');
  if (p == std::string::npos) { return path; }
  return path.substr(p + 1);
}

std::string portTight(const TraceNode& n) { return n.port + n.slice; }

std::string portSpaced(const TraceNode& n) {
  if (n.slice.empty()) { return n.port; }
  return n.port + " " + n.slice;
}

std::string fileLineText(const TraceNode& n) {
  return n.file + ":" + std::to_string(n.line);
}

std::string joinWarnings(const std::vector<std::string>& w) {
  std::string s;
  for (size_t i = 0; i < w.size(); ++i) {
    if (i > 0) { s += " · "; }
    s += w[i];
  }
  return s;
}

}  // namespace sig
