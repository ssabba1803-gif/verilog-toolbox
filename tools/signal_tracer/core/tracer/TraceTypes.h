#pragma once
#include <string>
#include <vector>

namespace sig {

enum class TraceRole { Driver, Load, TopIn, TopOut };

// 추적 결과의 노드 하나 (Driver / Load / Top Input / Top Output).
struct TraceNode {
  TraceRole role = TraceRole::Load;
  std::string instance;  // "chip_top.u_apb_reg" 또는 "chip_top"
  std::string module;
  std::string file;
  int line = 0;
  std::string port;     // "o_irq_vec"
  std::string slice;    // 정규화한 연결 범위 ("[3:0]", "[0]")
  int width = 1;        // 연결 폭(bit)
  bool fullBus = true;  // 요청 범위를 전체 버스로 덮는가
  std::string topNet;   // 붙어 있는 넷 이름
  std::string note;     // "출력 구동" / "전체 버스" / "비트 슬라이스" ...
};

// 신호 하나 추적 결과.
struct TraceResult {
  bool ok = false;      // 요청 문법이 올바른가
  bool found = false;   // 넷 또는 연결 끝점을 찾았는가
  std::string request;  // 요청 원문
  std::string signal;   // 넷 이름
  std::string sliceText;  // 요청 범위 표기 (스칼라 전체면 "")
  int width = 1;        // 추적 범위 폭(bit)
  int netWidth = 1;     // 넷 전체 폭(bit)
  std::string topName;
  std::vector<TraceNode> drivers;
  std::vector<TraceNode> topIns;
  std::vector<TraceNode> loads;
  std::vector<TraceNode> topOuts;
  std::vector<std::string> wires;     // 경유 wire (시작 넷 포함)
  std::vector<std::string> warnings;  // Driver 0건/2건 등 경고
  double elapsedMs = 0.0;             // 이 신호 추적 소요(ms)
};

// 여러 신호 일괄 추적 결과와 시간.
struct BatchResult {
  std::vector<TraceResult> results;
  double indexBuildMs = 0.0;  // 인덱스 생성 시간
  double traceMs = 0.0;       // 전체 추적 합계 시간
  double totalMs() const { return indexBuildMs + traceMs; }
};

}  // namespace sig
