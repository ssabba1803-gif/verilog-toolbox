#include "GraphIndex.h"
#include <unordered_set>

namespace sig {

GraphIndex::GraphIndex(const DesignGraph& g) : g_(g) {
  netByName_.reserve(g.nets.size() * 2 + 8);
  for (size_t i = 0; i < g.nets.size(); ++i) {
    netByName_.emplace(g.nets[i].name, i);
  }
  for (size_t i = 0; i < g.endpoints.size(); ++i) {
    const std::string& net = g.endpoints[i].topNet;
    if (net.empty()) { continue; }
    byNet_[net].push_back(i);
  }
  for (size_t i = 0; i < g.aliases.size(); ++i) {
    const NetAlias& a = g.aliases[i];
    aliasAdj_[a.fromNet].push_back(i);
    if (a.toNet != a.fromNet) { aliasAdj_[a.toNet].push_back(i); }
  }
}

// 이스케이프 식별자는 slang 계층 경로에서 끝에 공백이 붙는다. UI가 양끝
// 공백을 자른 이름도 찾도록 공백을 붙인 키를 한 번 더 시도한다.
std::string GraphIndex::resolveName(const std::string& name) const {
  const bool known = netByName_.count(name) > 0 || byNet_.count(name) > 0 ||
                     aliasAdj_.count(name) > 0;
  if (known || name.empty() || name.back() == ' ') { return name; }
  const std::string spaced = name + " ";
  const bool spacedKnown = netByName_.count(spaced) > 0 ||
                           byNet_.count(spaced) > 0 ||
                           aliasAdj_.count(spaced) > 0;
  return spacedKnown ? spaced : name;
}

const NetInfo* GraphIndex::findNet(const std::string& name) const {
  auto it = netByName_.find(name);
  if (it == netByName_.end()) { return nullptr; }
  return &g_.nets[it->second];
}

int GraphIndex::netWidth(const std::string& name) const {
  const NetInfo* n = findNet(name);
  if (n == nullptr || n->width < 1) { return 1; }
  return n->width;
}

// 별칭(assign/direct)을 따라 이어진 넷 이름을 방문 순서대로 모은다.
std::vector<std::string> GraphIndex::collectWires(
    const std::string& start) const {
  std::vector<std::string> order;
  std::vector<std::string> queue{start};
  std::unordered_set<std::string> seen{start};
  for (size_t qi = 0; qi < queue.size(); ++qi) {
    // queue가 push_back으로 재할당되면 참조가 무효화되므로 복사한다.
    const std::string net = queue[qi];
    order.push_back(net);
    auto it = aliasAdj_.find(net);
    if (it == aliasAdj_.end()) { continue; }
    for (size_t ai : it->second) {
      const NetAlias& a = g_.aliases[ai];
      const std::string& other = a.fromNet == net ? a.toNet : a.fromNet;
      if (seen.insert(other).second) { queue.push_back(other); }
    }
  }
  return order;
}

}  // namespace sig
