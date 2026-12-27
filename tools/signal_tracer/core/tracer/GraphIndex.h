#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include "SignalTypes.h"
#include "SliceRange.h"
#include "TraceTypes.h"

namespace sig {

// DesignGraph를 한 번 인덱싱해 여러 신호를 빠르게 추적한다.
class GraphIndex {
 public:
  explicit GraphIndex(const DesignGraph& g);
  TraceResult trace(const std::string& signal) const;
  const NetInfo* findNet(const std::string& name) const;
  int netWidth(const std::string& name) const;
  const DesignGraph& graph() const { return g_; }

 private:
  const DesignGraph& g_;
  std::unordered_map<std::string, std::vector<size_t>> byNet_;
  std::unordered_map<std::string, std::vector<size_t>> aliasAdj_;
  std::unordered_map<std::string, size_t> netByName_;
  std::string resolveName(const std::string& name) const;
  std::vector<std::string> collectWires(const std::string& start) const;
  void addEndpoints(const std::string& net, SliceRange req,
                    TraceResult& out) const;
};

}  // namespace sig
