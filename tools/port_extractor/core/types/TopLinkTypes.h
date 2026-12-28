#pragma once
#include <string>
#include <vector>

namespace vpe {
// Top 파일 인스턴스 하나의 포트별 연결 결과.
struct TopPortLink {
  std::string portName;
  std::string netName;  // Top Net Name (예: clk_sys, w_data[7:0], 1'b0)
  std::string topType;  // input | output | inout | wire | const | ""
  // topType이 wire일 때 같은 넷에 물린 다른 인스턴스 경로(쉼표 구분).
  std::string connectedTo;
};

// Top 파일 안에서 같은 서브 모듈의 인스턴스 하나.
struct TopInstanceLink {
  std::string path;  // Top 기준 인스턴스 경로 (예: u_ch0, g_ch[0].u_rep)
  int line = 0;
  std::vector<TopPortLink> ports;
};

// 추출한 모듈 하나에 대한 Top 연동 결과.
struct ModuleTopLink {
  std::string moduleName;
  std::string topFile;
  std::vector<TopInstanceLink> instances;
  int selected = 0;
};
}  // namespace vpe
