#pragma once
#include <string>
#include <vector>
#include "TopLinkTypes.h"
#include "WidthState.h"

namespace vpe {
struct PortInfo {
  std::string moduleName;
  std::string name;
  std::string direction;
  int bitDepth = 0;
  bool widthKnown = false;
  // 폭을 확정하지 못했을 때 Bit Depth 열에 그대로 보여 줄 식.
  std::string widthExpr;
  WidthState widthState = WidthState::Unresolved;
  std::string declaration;
  std::string range;
  std::string array;
  std::string dataType;
  std::string parseStatus = "ok";
  std::string warning;
  std::string comment;
  std::string sourceFile;
  int sourceLine = 0;
  // 선택한 Top Verilog 파일에서 찾은 인스턴스 연결(Top Builder 입력용).
  std::string topNetName;
  std::string topType;
  // Top wire/reg 넷에 연결된 인스턴스·Top 로직 표시(없으면 미연결).
  std::string connectedTo;
  // USE_FPGA 조건 열 값(빈칸 = 조건 없음, NO_PORT · NC · ON 시 연결 넷).
  std::string useFpga;
  // Top 로직 연결 점검 문장(노란색 표시 대상).
  std::string checkNote;
  TopCheckInfo checkInfo;
  // Top Type이 concat일 때의 연접 분해 항목.
  std::vector<TopConcatItem> concatItems;
};

inline std::string portKey(const std::string& module,
                           const std::string& name) {
  return module + "\x1f" + name;
}
}  // namespace vpe
