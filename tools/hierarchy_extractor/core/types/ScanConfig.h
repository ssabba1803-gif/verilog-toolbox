#pragma once
#include <map>
#include <string>
#include <vector>

namespace hv {

// Inputs can be folders, .v/.sv files, .vh/.svh headers, or .f filelists.
struct ScanConfig {
  std::vector<std::string> inputs;
  std::vector<std::string> excludes;
  std::map<std::string, std::string> defines;
  std::vector<std::string> extraIncludeDirs;
  std::string topModule;  // empty = auto (select only when 1 candidate)
  // false면 계층만 뽑고 무거운 포트 연결·넷 그래프는 생략한다(Hierarchy 전용).
  bool collectConnections = true;
};

}  // namespace hv
