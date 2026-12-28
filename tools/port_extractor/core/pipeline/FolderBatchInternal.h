#pragma once
#include <set>
#include <string>
#include "FolderBatch.h"

namespace vpe {
namespace batch {

// 실패한 분석 결과에서 첫 오류를 3단 배지 재료로 옮긴다.
void describeError(const ExtractResult& res, BatchItemResult& item);
// 성공한 분석 결과의 경고를 경고 재료로 옮긴다.
void describeWarnings(const ExtractResult& res, BatchItemResult& item);

// 한 파일을 분석·저장해 결과를 item에 채운다(성공 true).
bool tryExtractOne(const ExtractConfig& cfg, ExtractResult& res,
                   const std::string& stamp, std::set<std::string>& used,
                   BatchItemResult& item);

// 같은 폴더에 같은 이름의 출력이 겹치지 않게 _2, _3 ... 을 붙인다.
std::string uniqueBaseName(const std::string& dir, const std::string& base,
                           std::set<std::string>& used);

// 5열 Ports Excel 한 개만 임시 파일 작성 → 원자적 교체로 저장한다.
bool saveSingleXlsx(const ExtractConfig& cfg, ExtractResult& res,
                    const std::string& base, const std::string& stamp,
                    std::string& outPath, std::string& error);

}  // namespace batch
}  // namespace vpe
