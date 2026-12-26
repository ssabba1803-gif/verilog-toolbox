#pragma once
#include <fstream>
#include <string>
#include <utility>
#include <vector>
#include "exporter/PortDiff.h"

namespace pdtest {

inline vpe::PortInfo mkPort(const std::string& name, const std::string& dir,
                            int width) {
  vpe::PortInfo p;
  p.moduleName = "top";
  p.name = name;
  p.direction = dir;
  p.bitDepth = width;
  p.widthKnown = true;
  p.parseStatus = "ok";
  return p;
}

inline vpe::ModuleInfo mkModule(const std::string& name,
                                std::vector<vpe::PortInfo> ports) {
  vpe::ModuleInfo m;
  m.name = name;
  m.ports = std::move(ports);
  return m;
}

inline bool hasChange(const vpe::PortDiffResult& d, vpe::ChangeKind kind,
                      const std::string& port, const std::string& before,
                      const std::string& after) {
  for (const vpe::ChangeEntry& e : d.changes) {
    if (e.kind == kind && e.portName == port && e.before == before &&
        e.after == after) {
      return true;
    }
  }
  return false;
}

inline bool writeText(const std::string& path, const std::string& text) {
  std::ofstream out(path, std::ios::binary | std::ios::trunc);
  if (!out.is_open()) { return false; }
  out << text;
  return out.good();
}

}  // namespace pdtest
