#pragma once
#include <string>

namespace vpe {
namespace autotop {

struct ScanResult {
  bool defines = false;
  bool instantiates = false;
};

// Verilog 텍스트에서 moduleName의 정의 여부와 인스턴스 여부(주석 무시).
ScanResult scanModuleUse(const std::string& code, const std::string& mod);
bool isVerilogName(const std::string& path);
bool hasTopHint(const std::string& path);

}  // namespace autotop
}  // namespace vpe
