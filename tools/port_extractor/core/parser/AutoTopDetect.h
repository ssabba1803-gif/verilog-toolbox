#pragma once
#include <string>
#include <vector>

namespace vpe {

// 같은 폴더에서 moduleName을 인스턴스하는 Top 후보 파일을 찾는다.
// 실제 인스턴스 연결 검증은 파이프라인의 Top 연동이 맡는다.
std::vector<std::string> findAutoTopCandidates(const std::string& inputFile,
                                               const std::string& moduleName);

}  // namespace vpe
