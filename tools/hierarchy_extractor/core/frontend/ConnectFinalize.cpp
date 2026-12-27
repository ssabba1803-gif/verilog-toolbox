#include "ConnectInternal.h"
#include "ConnectFilter.h"
#include "ConnectNames.h"
#include <unordered_map>
#include <unordered_set>

namespace hv {
namespace {

std::string nameOf(const ConnNameTable& table, ConnectKeys& keys,
                   const std::string& key) {
  const std::string rep = keys.find(key);
  auto it = table.name.find(rep);
  return it == table.name.end() ? std::string() : it->second;
}

void fillPorts(const RawConn& raw, ConnectKeys& keys,
               const ConnNameTable& table, ConnectGraph& out) {
  std::unordered_set<std::string> seen;
  for (const RawConnPort& rp : raw.ports) {
    const std::string name = nameOf(table, keys, rp.netKey);
    if (name.empty()) { continue; }
    ConnPort p = rp.port;
    p.net = name;
    const std::string id = p.instance + "|" + p.port + "|" + p.slice + "|" +
                           name;
    if (seen.insert(id).second) { out.ports.push_back(p); }
  }
  filterPassThroughPorts(out);
}

void fillAliases(const RawConn& raw, ConnectKeys& keys,
                 const ConnNameTable& table, ConnectGraph& out) {
  std::unordered_set<std::string> seen;
  for (const RawConnAlias& ra : raw.aliases) {
    const std::string a = nameOf(table, keys, ra.fromKey);
    const std::string b = nameOf(table, keys, ra.toKey);
    if (a.empty() || b.empty() || a == b) { continue; }
    if (!seen.insert(a + "|" + b).second) { continue; }
    ConnAlias al = ra.alias;
    al.fromNet = a;
    al.toNet = b;
    out.aliases.push_back(al);
  }
}

}  // namespace

void finalizeConnections(const RawConn& raw, ConnectGraph& out) {
  out = ConnectGraph{};
  out.topName = raw.topName;
  ConnectKeys keys;
  for (const std::string& k : raw.keys) { keys.ensure(k); }
  for (const auto& u : raw.unions) { keys.unite(u.first, u.second); }
  for (const RawConnAlias& al : raw.aliases) {
    keys.ensure(al.fromKey);
    keys.ensure(al.toKey);
  }
  const ConnNameTable table = buildNameTable(keys, raw.topName);
  std::unordered_map<std::string, size_t> netIndex;
  for (const RawConnNet& rn : raw.nets) {
    const std::string rep = keys.find(rn.symPath);
    const std::string name = nameOf(table, keys, rn.symPath);
    if (name.empty()) { continue; }
    const bool isBest = table.member.count(rep) &&
                        table.member.at(rep) == rn.symPath;
    auto it = netIndex.find(name);
    if (it != netIndex.end() && !isBest) { continue; }
    ConnNet n = rn.net;
    n.name = name;
    if (it == netIndex.end()) {
      netIndex[name] = out.nets.size();
      out.nets.push_back(n);
    } else {
      out.nets[it->second] = n;
    }
  }
  fillPorts(raw, keys, table, out);
  fillAliases(raw, keys, table, out);
}

}  // namespace hv
