#include <QVariantList>
#include <QVariantMap>
#include "backend/TopPipeline.h"

QString TopPipelineRunner::stepLine(int index, const QString& status,
                                    const QString& detail) const {
  QString token = status;
  QString rest = detail;
  const bool noTool = status == QLatin1String("SKIP") &&
      detail.startsWith(QStringLiteral("툴 없음"));
  if (noTool) {
    token = QStringLiteral("SKIP (툴 없음)");
    rest = detail.mid(QStringLiteral("툴 없음 · ").size());
  }
  const bool noFile = status == QLatin1String("SKIP") &&
      detail.startsWith(QStringLiteral("파일 없음"));
  if (noFile) {
    token = QStringLiteral("SKIP (파일 없음)");
    rest = detail.mid(QStringLiteral("파일 없음 · ").size());
  }
  const QString head = QString("[%1/%2] %3 — %4")
      .arg(index + 1).arg(kTopPipelineStepCount)
      .arg(labels_.value(index), token);
  return rest.isEmpty() ? head : head + " · " + rest;
}

QString TopPipelineRunner::buildSummary() const {
  static const char* kShort[] = {"엑셀", "생성", "L1", "L2", "외부"};
  QStringList parts;
  for (int i = 0; i < kTopPipelineStepCount; ++i) {
    QString token = statuses_.value(i);
    const QString d = details_.value(i);
    const bool isSkip = token == QLatin1String("SKIP");
    if (isSkip && d.contains(QStringLiteral("툴"))) {
      token = QStringLiteral("SKIP(툴 없음)");
    } else if (isSkip && d.contains(QStringLiteral("파일"))) {
      token = QStringLiteral("SKIP(파일 없음)");
    }
    parts << QString("%1 %2")
                 .arg(QString::fromUtf8(kShort[i]), token);
  }
  return parts.join(QStringLiteral(" · "));
}

QString TopPipelineRunner::stateText() const {
  if (state_ == QLatin1String("running")) { return QStringLiteral("실행 중"); }
  if (state_ == QLatin1String("done")) { return QStringLiteral("완료"); }
  if (state_ == QLatin1String("cancelled")) {
    return QStringLiteral("중단됨 (CANCELLED)");
  }
  return QStringLiteral("대기");
}

QVariantList TopPipelineRunner::stepsToVariant() const {
  QVariantList list;
  for (int i = 0; i < kTopPipelineStepCount; ++i) {
    QVariantMap m;
    m.insert("index", i + 1);
    m.insert("label", labels_.value(i));
    m.insert("status", statuses_.value(i));
    m.insert("detail", details_.value(i));
    list.append(m);
  }
  return list;
}

QVariantMap TopPipelineRunner::toVariantMap() const {
  QVariantMap map;
  map.insert("pipelineActive", active_);
  map.insert("pipelineRunning",
             active_ && state_ == QLatin1String("running") &&
                 !cancelRequested_);
  map.insert("pipelineState", state_);
  map.insert("pipelineCurrentStep", currentStep_);
  map.insert("pipelineSteps", stepsToVariant());
  map.insert("pipelineSummary", summary_);
  map.insert("pipelineOverall", overall_);
  map.insert("pipelineLog", log_.join(QLatin1Char('\n')));
  map.insert("pipelineStateText", stateText());
  QString progress = stateText();
  if (state_ == QLatin1String("running") && currentStep_ >= 0) {
    progress = QString("%1/%2 · %3")
        .arg(currentStep_ + 1).arg(kTopPipelineStepCount)
        .arg(labels_.value(currentStep_));
  }
  map.insert("pipelineProgressText", progress);
  return map;
}
