#pragma once
#include <string>
#include <utility>
#include <vector>
#include "../types/ConnectTypes.h"

namespace hv {

// 정규화 전 원시 연결 기록 (심볼 계층 경로를 키로 쓴다).
struct RawConnPort {
  ConnPort port;
  std::string netKey;
};
struct RawConnNet {
  std::string symPath;
  ConnNet net;
};
struct RawConnAlias {
  std::string fromKey;
  std::string toKey;
  ConnAlias alias;
};

struct RawConn {
  std::string topName;
  std::vector<std::string> keys;
  std::vector<std::pair<std::string, std::string>> unions;
  std::vector<RawConnPort> ports;
  std::vector<RawConnNet> nets;
  std::vector<RawConnAlias> aliases;
};

// 포트 연결 합집합으로 넷 이름을 정규화하고 ConnectGraph를 만든다.
void finalizeConnections(const RawConn& raw, ConnectGraph& out);

}  // namespace hv
