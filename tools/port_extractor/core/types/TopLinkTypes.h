#pragma once
#include <string>
#include <vector>

namespace vpe {
// 연접 연결({bb, cc, dd}) 하나의 항목 분해 결과.
struct TopConcatItem {
  std::string portName;   // 서브모듈 포트 이름
  std::string portBits;   // 포트 비트 범위(MSB부터 누적), 예: [15:8]
  std::string netName;    // Top 신호 이름 또는 상수 원문(13'd0)
  std::string netBits;    // 신호 비트 범위, 예: [7:0] (상수면 빈 값)
  std::string bitSource;  // 명시 | 선언 | 상수
  std::string type;       // wire | reg | const
};

// Top 로직 점검 위치(표의 짧은 문구·소스 미리보기 재료).
struct TopCheckInfo {
  std::string kind;      // assign | ff | comb | read
  std::string srcKind;   // read일 때 assign | ff | comb
  std::string file;      // 원본 파일 경로
  std::string fileBase;  // 표시용 파일명
  bool topFile = true;
  int line = 0;
  int endLine = 0;
  std::string expr;      // assign 식 등 짧은 설명
};

// Top 파일 인스턴스 하나의 포트별 연결 결과.
struct TopPortLink {
  std::string portName;
  std::string netName;  // Top Net Name (예: clk_sys, w_data[7:0], 1'b0)
  std::string topType;  // input|output|inout|wire|reg|const|concat|""
  // wire/reg일 때 같은 넷에 물린 다른 인스턴스·Top 로직 표시(쉼표 구분).
  std::string connectedTo;
  std::string useFpga;    // USE_FPGA 열 값(빈칸 · NO_PORT · NC · 넷 이름)
  std::string checkNote;  // Top 로직 연결 점검 문장(없으면 빈 값)
  TopCheckInfo checkInfo;  // 점검 위치 메타데이터(UI용)
  std::vector<TopConcatItem> concatItems;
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
