#pragma once
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace vpe {
struct SourceSnapshot {
  std::string text;
  std::string clean;  // 주석·문자열을 공백으로 가린 같은 길이 사본
  std::vector<std::string> lines;
  std::vector<size_t> starts;
  // 문장 경계·키워드 위치(오름차순). 포트가 많아도 매번 앞쪽 전체를
  // 되짚지 않도록 파일당 한 번만 모아 둔다.
  std::vector<size_t> semiPos;
  std::vector<size_t> rparenPos;
  std::vector<size_t> modulePos;
  std::vector<size_t> declPos;
};
std::shared_ptr<const SourceSnapshot> sourceSnapshotFor(
    const std::string& path);
// 테스트·단위 호출용: 원문에서 clean 과 위치 색인을 만든다.
SourceSnapshot makeSourceSnapshot(const std::string& rawText);
void buildScanIndex(SourceSnapshot& snap);
}  // namespace vpe
