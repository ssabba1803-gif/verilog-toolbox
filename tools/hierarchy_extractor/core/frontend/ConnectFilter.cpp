#include "ConnectFilter.h"
#include <string>
#include <unordered_map>
#include <vector>

namespace hv {
namespace {

std::string keyOf(const ConnPort& p) { return p.net + "|" + p.direction; }

bool hasDeeper(const std::vector<std::string>& insts,
               const std::string& inst) {
  for (const std::string& other : insts) {
    if (other.size() <= inst.size() + 1) { continue; }
    if (other.compare(0, inst.size() + 1, inst + ".") == 0) { return true; }
  }
  return false;
}

std::string ancestorKey(const ConnPort& p) {
  return p.net + "|" + p.direction;
}

}  // namespace

void filterPassThroughPorts(ConnectGraph& out) {
  std::unordered_map<std::string, std::vector<std::string>> instByKey;
  for (const ConnPort& p : out.ports) {
    if (p.instance == out.topName) { continue; }
    if (p.direction != "Input" && p.direction != "Output") { continue; }
    instByKey[keyOf(p)].push_back(p.instance);
  }
  std::vector<ConnPort> kept;
  kept.reserve(out.ports.size());
  for (const ConnPort& p : out.ports) {
    const bool boundary = p.instance != out.topName &&
                          (p.direction == "Input" ||
                           p.direction == "Output");
    if (!boundary) {
      kept.push_back(p);
      continue;
    }
    const auto it = instByKey.find(ancestorKey(p));
    if (it == instByKey.end() || !hasDeeper(it->second, p.instance)) {
      kept.push_back(p);
    }
  }
  out.ports = std::move(kept);
}

}  // namespace hv
