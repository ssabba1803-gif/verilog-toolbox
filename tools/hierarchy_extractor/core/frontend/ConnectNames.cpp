#include "ConnectNames.h"
#include <algorithm>

namespace hv {
namespace {

int dotsOf(const std::string& s) {
  return static_cast<int>(std::count(s.begin(), s.end(), '.'));
}

bool betterName(const std::string& a, const std::string& b) {
  const int da = dotsOf(a);
  const int db = dotsOf(b);
  if (da != db) { return da < db; }
  if (a.size() != b.size()) { return a.size() < b.size(); }
  return a < b;
}

std::string relToTop(const std::string& key, const std::string& top) {
  const std::string prefix = top + ".";
  if (key.size() > prefix.size() &&
      key.compare(0, prefix.size(), prefix) == 0) {
    return key.substr(prefix.size());
  }
  return key;
}

}  // namespace

void ConnectKeys::ensure(const std::string& k) {
  if (k.empty()) { return; }
  if (parent_.find(k) == parent_.end()) { parent_[k] = k; }
}

std::string ConnectKeys::find(std::string k) {
  std::string r = k;
  while (true) {
    auto it = parent_.find(r);
    if (it == parent_.end() || it->second == r) { break; }
    r = it->second;
  }
  while (k != r) {
    auto it = parent_.find(k);
    if (it == parent_.end()) { break; }
    const std::string next = it->second;
    it->second = r;
    k = next;
  }
  return r;
}

void ConnectKeys::unite(const std::string& a, const std::string& b) {
  if (a.empty() || b.empty()) { return; }
  ensure(a);
  ensure(b);
  const std::string ra = find(a);
  const std::string rb = find(b);
  if (ra != rb) { parent_[rb] = ra; }
}

std::vector<std::string> ConnectKeys::allKeys() const {
  std::vector<std::string> out;
  out.reserve(parent_.size());
  for (const auto& kv : parent_) { out.push_back(kv.first); }
  return out;
}

ConnNameTable buildNameTable(ConnectKeys& keys, const std::string& topName) {
  ConnNameTable table;
  for (const auto& kv : keys.parent()) {
    const std::string key = kv.first;
    const std::string rep = keys.find(key);
    const std::string rel = relToTop(key, topName);
    auto it = table.name.find(rep);
    if (it == table.name.end()) {
      table.name[rep] = rel;
      table.member[rep] = key;
      continue;
    }
    if (betterName(rel, it->second)) {
      it->second = rel;
      table.member[rep] = key;
    }
  }
  return table;
}

}  // namespace hv
