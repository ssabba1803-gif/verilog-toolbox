#pragma once
#include <functional>
#include <string>
#include <vector>
#include "ExtractPipeline.h"

namespace vpe {

// 일괄 추출 한 파일의 결과(성공하면 outputXlsx, 실패하면 3단 오류 재료).
struct BatchItemResult {
  std::string input = "";
  std::string outputXlsx = "";
  bool ok = false;
  std::string moduleName = "";
  int portCount = 0;
  std::string error = "";
  std::string hint = "";
  std::string kind = "code";  // code(Verilog) | env(저장/환경)
  int line = 0;
  int column = 0;
  std::string code = "";
  std::string snippet = "";
  int errorCount = 0;
  // 성공했지만 경고가 남은 경우(예: 누락된 `include) 첫 경고 재료.
  int warningCount = 0;
  int warningLine = 0;
  std::string warningCode = "";
  std::string warning = "";
  std::string warningSnippet = "";
  std::string warningHint = "";
};

struct BatchResult {
  bool ok = false;          // 폴더 수준 실행 가능 여부(선택 0건 등)
  std::string error = "";
  int success = 0;
  int failed = 0;
  std::vector<BatchItemResult> items;
};

using BatchProgressFn =
    std::function<void(int done, int total, const std::string& input)>;

// 입력 파일마다 최상위 모듈 포트를 뽑아 5열 Ports .xlsx 하나만 저장한다.
// 파싱·저장 실패는 건너뛰고 결과 목록에 실패 사유를 담는다.
BatchResult extractBatch(const std::vector<std::string>& inputs,
                         const ExtractConfig& baseConfig, Frontend& frontend,
                         const std::string& tempBase,
                         const std::string& stamp,
                         const BatchProgressFn& progress = nullptr);

}  // namespace vpe
