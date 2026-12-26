#pragma once
#include <QString>
#include "types/RtlDesign.h"

namespace apb {
namespace sim {

struct SimTools {
  QString iverilog;
  QString vvp;
  bool ok = false;
};

struct SimRunResult {
  bool ran = false;     // 도구가 있어 실제로 실행했는지
  bool pass = false;
  bool timedOut = false;
  int checks = 0;
  int errors = 0;
  QString title;        // 팝업 제목
  QString log;          // 복사 가능한 요약 + 도구 출력
};

// QStandardPaths로 로컬 iverilog/vvp를 찾는다(없으면 ok=false).
SimTools locateSimTools();

// 도구가 없을 때 보여 줄 안내 문구.
QString missingToolsMessage();

// 도구가 없을 때 돌려주는 결과(미설치 분기 테스트용).
SimRunResult missingToolsResult();

// 임시 폴더에 RTL + 자동 TB를 쓰고 iverilog -g2001로 컴파일한 뒤
// vvp로 실행한다(타임아웃 가드 포함). 도구가 없으면 ran=false,
// log=missingToolsMessage()로 돌려준다.
SimRunResult runLocalSimulation(const RtlDesign& design,
                                const QString& moduleName,
                                int timeoutMs = 60000);

}  // namespace sim
}  // namespace apb
