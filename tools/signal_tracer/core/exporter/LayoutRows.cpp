#include "LayoutInternal.h"
#include "Theme.h"

namespace sig {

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
  if (n.role == TraceRole::TopOut) { return theme::kAccent; }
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
