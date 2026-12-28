#pragma once
#include <set>
#include <string>
#include <vector>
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

// 폴더 Top 매칭 일괄 추출(인스턴스 단위 실행).
bool sameFolderPath(const std::string& a, const std::string& b);
void appendTopSupport(const std::vector<std::string>& inputs,
                      const std::string& file, const std::string& topFile,
                      ExtractConfig& cfg);
bool runTopInstance(const std::string& file, const FolderTopInstance& inst,
                    const ExtractConfig& base, const BatchTopOptions& top,
                    const std::vector<std::string>& inputs, Frontend& fe,
                    const std::string& tempBase, const std::string& stamp,
                    std::set<std::string>& used, BatchItemResult& item);
bool hasTopInstanceFor(const std::vector<FolderTopInstance>& insts,
                       const std::string& file);
bool runDefaultFile(const std::string& file, const ExtractConfig& base,
                    Frontend& fe, const std::string& tempBase,
                    const std::string& stamp, std::set<std::string>& used,
                    BatchItemResult& item);

}  // namespace batch
}  // namespace vpe
