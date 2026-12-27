#include "VpeAppController.h"

void VpeAppController::resetSteps() {
  steps_.clear();
  const char* names[6] = {"파일 읽기·인코딩", "Verilog 문법 분석",
      "최상위 모듈 선택", "포트·폭 추출", "구조 검증",
      "Excel·보고서 저장"};
  for (int i = 0; i < 6; ++i) {
    QVariantMap s;
    s["name"] = QString::fromUtf8(names[i]);
    s["state"] = "waiting";
    steps_.append(s);
  }
  progressPercent_ = 0;
}

void VpeAppController::setStep(int index, const QString& state) {
  if (index < 0 || index >= steps_.size()) { return; }
  QVariantMap s = steps_[index].toMap();
  s["state"] = state;
  steps_[index] = s;
  int done = 0;
  for (const QVariant& v : steps_) {
    QString st = v.toMap().value("state").toString();
    if (st == "done" || st == "warning" || st == "skipped") { ++done; }
  }
  progressPercent_ = (done * 100) / steps_.size();
}
