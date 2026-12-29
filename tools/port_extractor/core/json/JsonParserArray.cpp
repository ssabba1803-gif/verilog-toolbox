#include "JsonParserClass.h"
#include <optional>

namespace vpe {
namespace {
// 중첩 구문을 하나 들어갈 때마다 깊이를 세고, 상한을 넘으면 파싱을 멈춘다.
struct DepthGuard {
  int& d;
  bool ok;
  explicit DepthGuard(int& depth)
      : d(depth), ok(++depth <= JsonParser::kMaxDepth) {}
  ~DepthGuard() { --d; }
};
}  // namespace

std::optional<JsonValue> JsonParser::parseArray() {
  DepthGuard g(depth_);
  if (!g.ok) { return std::nullopt; }
  JsonValue arr;
  arr.type = JsonType::Array;
  ++pos_;
  skipWs();
  if (pos_ < t_.size() && t_[pos_] == ']') { ++pos_; return arr; }
  while (pos_ < t_.size()) {
    auto val = parseValue();
    if (!val.has_value()) { return std::nullopt; }
    arr.items.push_back(*val);
    skipWs();
    if (pos_ >= t_.size()) { return std::nullopt; }
    if (t_[pos_] == ',') { ++pos_; continue; }
    if (t_[pos_] != ']') { return std::nullopt; }
    ++pos_;
    return arr;
  }
  return std::nullopt;
}

std::optional<JsonValue> JsonParser::parseObject() {
  DepthGuard g(depth_);
  if (!g.ok) { return std::nullopt; }
  JsonValue obj;
  obj.type = JsonType::Object;
  ++pos_;
  skipWs();
  if (pos_ < t_.size() && t_[pos_] == '}') { ++pos_; return obj; }
  while (pos_ < t_.size()) {
    skipWs();
    auto key = parseString();
    if (!key.has_value()) { return std::nullopt; }
    skipWs();
    if (pos_ >= t_.size() || t_[pos_] != ':') { return std::nullopt; }
    ++pos_;
    auto val = parseValue();
    if (!val.has_value()) { return std::nullopt; }
    obj.fields.emplace_back(*key, *val);
    skipWs();
    if (pos_ >= t_.size()) { return std::nullopt; }
    if (t_[pos_] == ',') { ++pos_; continue; }
    if (t_[pos_] != '}') { return std::nullopt; }
    ++pos_;
    return obj;
  }
  return std::nullopt;
}
}  // namespace vpe
