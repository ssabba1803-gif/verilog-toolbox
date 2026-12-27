#pragma once
#include <string>
#include <vector>

namespace sig {

enum class PortDir { Input, Output, Inout };

// 계층 인스턴스 노드. Top은 path == topName, isTop=true.
struct InstanceNode {
  std::string path;    // "chip_top.u_apb_reg"
  std::string module;  // "apb_reg_slave"
  std::string file;    // "apb_reg_slave.v"
  int line = 0;        // 인스턴스 선언 줄
  bool isTop = false;
};

// Hierarchy Extractor(slang) 캐시의 포트 연결 한 끝점.
// topNet은 이 포트가 붙은 상위 넷 이름, slice는 그 넷에서 잘라 쓰는 범위다.
struct PortEndpoint {
  std::string instance;  // 인스턴스 경로 ("chip_top" = Top 자체 포트)
  std::string module;
  std::string file;
  int line = 0;          // 포트 선언 줄
  std::string port;      // "o_irq_vec"
  std::string slice;     // ""=전체, "[0]"=비트, "[3:0]"=부분 범위
  PortDir direction = PortDir::Input;
  std::string topNet;    // 연결된 넷 이름, 미연결이면 ""
};

// 넷(wire/reg/logic) 선언 정보. 트렁크 폭과 표시에 쓴다.
struct NetInfo {
  std::string name;
  int width = 1;
  std::string kind;  // "wire" / "reg" / "logic" / "port"
  std::string file;
  int line = 0;
};

// 경유 wire 별칭. assign 등으로 두 넷 이름이 같은 신호가 될 때.
struct NetAlias {
  std::string fromNet;
  std::string toNet;
  std::string kind;  // "assign" / "direct" / "port"
  std::string file;
  int line = 0;
};

// 추적기가 받는 계층/연결 그래프 전체.
struct DesignGraph {
  std::string topName;
  std::vector<InstanceNode> instances;
  std::vector<PortEndpoint> endpoints;
  std::vector<NetInfo> nets;
  std::vector<NetAlias> aliases;
};

}  // namespace sig
