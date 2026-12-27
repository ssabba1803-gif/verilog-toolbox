#include "backend/MemAppController.h"
#include <QFileInfo>
#include "ErrorHint.h"
#include "parser/InitFile.h"

void MemAppController::convertInit(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    failSettings(".hex ↔ .coe 변환", "변환할 파일 경로가 비어 있습니다.",
                 "[.hex ↔ .coe 변환]으로 파일을 고르세요.");
    return;
  }
  QString outPath;
  QString err;
  if (!mem::convertInitFile(path, outPath, err)) {
    errorText_ = convertErrorText(path, err);
    statusText_ = ".hex ↔ .coe 변환에 실패했습니다.";
    pushUi();
    return;
  }
  lastConvertPath_ = outPath;
  errorText_.clear();
  statusText_ = "초기값 파일을 변환했습니다: " + QFileInfo(outPath).fileName();
  pushUi();
}
