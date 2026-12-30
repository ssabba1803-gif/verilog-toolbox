#include "backend/StubAppController.h"
#include <QUrl>

StubAppController::StubAppController(QObject* parent) : QObject(parent) {
  statusText_ = QStringLiteral(
      "Verilog(.v) 모듈 파일을 여세요. 내부 로직은 지우고 "
      "출력만 상수/1-clk FF로 만든 스텁을 생성합니다.");
  pushUi();
}

QString StubAppController::normalizePath(const QString& pathOrUrl) const {
  const QUrl url(pathOrUrl);
  if (url.isLocalFile()) { return url.toLocalFile(); }
  return pathOrUrl.trimmed();
}
