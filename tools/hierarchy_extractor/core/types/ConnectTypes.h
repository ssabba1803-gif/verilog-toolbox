#pragma once
#include <string>
#include <vector>

namespace hv {

// Signal Tracer로 넘기는 포트 연결 그래프 조각 (slang 엘라보레이션에서 수집).
struct ConnPort {
  std::string instance;   // "chip_top.u_apb_reg" (Top 자체 포트면 Top 이름)
  std::string module;
  std::string file;       // 정의 파일 (상대 경로)
  int line = 0;           // 포트 선언 줄
  std::string port;
  std::string slice;      // ""=전체, "[0]", "[3:0]"
  std::string direction;  // "Input" / "Output" / "Inout"
  std::string net;        // 연결된(정규화된) 넷 이름, 미연결이면 ""
};

// 넷(wire/reg) 선언 하나.
struct ConnNet {
  std::string name;
  int width = 1;
  std::string kind;  // "wire" / "reg"
  std::string file;
  int line = 0;
};

// assign으로 이어진 경유 net 별칭.
struct ConnAlias {
  std::string fromNet;
  std::string toNet;
  std::string kind;  // "assign"
  std::string file;
  int line = 0;
};

struct ConnectGraph {
  std::string topName;
  std::vector<ConnPort> ports;
  std::vector<ConnNet> nets;
  std::vector<ConnAlias> aliases;
};

}  // namespace hv
