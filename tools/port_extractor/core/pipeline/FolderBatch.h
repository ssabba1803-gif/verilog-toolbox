#pragma once
#include <functional>
#include <string>
#include <vector>
#include "ExtractPipeline.h"
#include "FolderTop.h"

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
  // 실제 저장 파일명(확장자 없음)과 Top 인스턴스 경로(기본 추출이면 빈 값).
  std::string outputBase = "";
  std::string instancePath = "";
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

// 폴더 Top 매칭 일괄 추출 옵션.
struct BatchTopOptions {
  std::string topFile = "";
  std::string topModule = "";
  std::vector<FolderTopInstance> instances;  // Top 직계 자식 인스턴스
};

// Top에 인스턴스된 파일은 인스턴스별 <인스턴스명>.xlsx로(Top 연결 열 포함),
// 인스턴스되지 않은 파일은 기존처럼 <파일명>_ports.xlsx로 추출한다.
BatchResult extractBatchWithTop(const std::vector<std::string>& inputs,
                                const ExtractConfig& baseConfig,
                                const BatchTopOptions& topOpts,
                                Frontend& frontend,
                                const std::string& tempBase,
                                const std::string& stamp,
                                const BatchProgressFn& progress = nullptr);

}  // namespace vpe
