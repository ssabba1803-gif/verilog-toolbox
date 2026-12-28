#include "backend/HierAppController.h"
#include <QRegularExpression>
#include "ErrorHint.h"
#include "backend/HierLoadBridge.h"

void HierAppController::applyOptionsToConfig(const QString& excludes,
                                             const QString& defines) {
  const QRegularExpression sep(QStringLiteral("[,;\\n]"));
  const QStringList ex = excludes.split(sep, Qt::SkipEmptyParts);
  for (const QString& e : ex) {
    const QString t = e.trimmed();
    if (!t.isEmpty()) { cfg_.excludes.push_back(t.toStdString()); }
  }
  const QStringList defs = defines.split(sep, Qt::SkipEmptyParts);
  for (const QString& d : defs) {
    const QString t = d.trimmed();
    if (t.isEmpty()) { continue; }
    const int eq = t.indexOf('=');
    if (eq < 0) {
      cfg_.defines[t.toStdString()] = "";
      continue;
    }
    cfg_.defines[t.left(eq).trimmed().toStdString()] =
        t.mid(eq + 1).trimmed().toStdString();
  }
}

void HierAppController::extract() {
  // 계층만 먼저 뽑는다: 무거운 포트 연결·넷 그래프는 Signal Tracer가
  // 이 캐시를 요청할 때 백그라운드로 따로 만든다.
  cfg_.collectConnections = false;
  statusText_ = QStringLiteral("불러오는 중… %1").arg(inputLabel_);
  errorText_.clear();
  pushUi();
  load_->begin(cfg_);
}

void HierAppController::applyResult() {
  savedNote_.clear();
  ui_ = QVariantMap();
  if (!result_.fatalError.empty()) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        inputLabel_, QString::fromStdString(result_.fatalError),
        QStringLiteral("경로와 입력 파일이 Verilog/SystemVerilog인지 확인하세요."));
    statusText_ = QStringLiteral("추출하지 못했습니다. 오류 내용을 확인하세요.");
    pushUi();
    return;
  }
  errorText_.clear();
  cacheSerial_++;
  resetTreeState();
  if (result_.selectedTop.empty()) {
    statusText_ = QStringLiteral("Top 후보가 %1개입니다. 드롭다운에서 Top을 "
                                 "선택하세요.")
        .arg(static_cast<int>(result_.topCandidates.size()));
    pushUi();
    return;
  }
  if (!result_.diagnostics.empty()) {
    statusText_ = QStringLiteral("추출 완료(오류가 있어도 읽히는 부분까지 추출). "
                                 "진단 %1건.")
        .arg(static_cast<int>(result_.diagnostics.size()));
    pushUi();
    return;
  }
  statusText_ = QStringLiteral("추출 완료: %1개 인스턴스, 최대 깊이 %2.")
      .arg(static_cast<int>(result_.nodes.size())).arg(result_.maxDepth);
  pushUi();
}

void HierAppController::selectTop(const QString& top) {
  cfg_.topModule = top.toStdString();
  if (hasInput_) { extract(); }
}

void HierAppController::applyOptions(const QString& excludes,
                                     const QString& defines) {
  excludeText_ = excludes;
  definesText_ = defines;
  applyOptionsToConfig(excludes, defines);
  if (hasInput_) {
    extract();
    return;
  }
  pushUi();
}
