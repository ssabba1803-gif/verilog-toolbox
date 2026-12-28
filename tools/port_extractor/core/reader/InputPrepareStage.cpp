#include "InputPrepareUtil.h"
#include "InputPrepareDiag.h"
#include "InputPreparer.h"
#include "InputStage.h"

namespace vpe {
void applyStage(PreparedInputs& p, const std::string& input,
                const std::string& text) {
  StageOutput so = stageForSlang(p.tempDir, input, text, p.includeDirs,
                                 p.headerTexts);
  if (!so.staged) {
    addPrepareError(p, input, "vpe-stage",
        "ASCII 임시 폴더에 소스·헤더를 복사하지 못했습니다",
        "임시 폴더의 쓰기 권한과 남은 공간을 확인하세요.");
    return;
  }
  p.utf8Files.push_back(so.srcFile);
  p.includeDirs = so.includeDirs;
  for (const auto& kv : so.stagedToOrig) {
    p.utf8ToOriginal[kv.first] = kv.second;
  }
}
}  // namespace vpe
