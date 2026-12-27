#include "backend/ApbDiffController.h"
#include <QClipboard>
#include <QGuiApplication>

void ApbDiffController::copySummary() {
  QStringList lines;
  lines << "맵 비교 결과";
  lines << QString("예전: %1").arg(oldPath_);
  lines << QString("새 맵: %1").arg(newPath_);
  lines << summaryText_;
  lines << headerLines_;
  for (const QVariant& v : entries_) {
    const QVariantMap e = v.toMap();
    lines << QString("[%1] %2 %3: %4 → %5%6")
                 .arg(e.value("kindLabel").toString(),
                      e.value("scope").toString(), e.value("name").toString(),
                      e.value("before").toString(),
                      e.value("after").toString(),
                      e.value("headerImpact").toBool()
                          ? "  (C 헤더 영향 있음)" : "");
  }
  QGuiApplication::clipboard()->setText(lines.join("\n"));
  statusText_ = "비교 결과를 클립보드에 복사했습니다.";
  pushUi();
}
