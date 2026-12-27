#pragma once
#include <string>
#include <unordered_map>
#include <vector>

namespace hv {

// 포트 연결 합집합(Union-Find). 키는 심볼 계층 경로다.
class ConnectKeys {
 public:
  void ensure(const std::string& k);
  std::string find(std::string k);
  void unite(const std::string& a, const std::string& b);
  std::vector<std::string> allKeys() const;
  const std::unordered_map<std::string, std::string>& parent() const {
    return parent_;
  }

 private:
  std::unordered_map<std::string, std::string> parent_;
};

// 대표 키 -> 표시 이름과 그 이름의 근거가 된 멤버 키.
struct ConnNameTable {
  std::unordered_map<std::string, std::string> name;
  std::unordered_map<std::string, std::string> member;
};

ConnNameTable buildNameTable(ConnectKeys& keys, const std::string& topName);

}  // namespace hv
