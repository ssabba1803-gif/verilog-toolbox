#pragma once
#include <string>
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
  // Top wire 넷에 함께 연결된 다른 인스턴스 경로(없으면 미연결).
  std::string connectedTo;
};

inline std::string portKey(const std::string& module,
                           const std::string& name) {
  return module + "\x1f" + name;
}
}  // namespace vpe
