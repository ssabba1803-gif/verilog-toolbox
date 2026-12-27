#include "backend/StAppController.h"
#include <algorithm>
#include "tracer/SignalQuery.h"

void StAppController::refreshSuggestions() {
  suggestions_.clear();
  const QString q = query_.trimmed();
  const int kMax = 12;
  for (const QString& name : signalList_) {
    if (suggestions_.size() >= kMax) { break; }
    if (!q.isEmpty() && !name.contains(q, Qt::CaseInsensitive)) { continue; }
    suggestions_.push_back(name);
  }
}

void StAppController::setQuery(const QString& text) {
  query_ = text;
  refreshSuggestions();
  pushUi();
}

void StAppController::trace(const QString& signal) {
  const QString wanted = signal.trimmed();
  if (!hasGraph_) {
    failSettings(QStringLiteral("신호 추적"),
        QStringLiteral("먼저 Hierarchy 캐시를 불러오거나 RTL 폴더를 여세요."),
        QStringLiteral("[Hierarchy 캐시 사용] 또는 [폴더 열기]를 누르세요."));
    return;
  }
  query_ = wanted;
  trac_ = sig::traceSignal(graph_, wanted.toStdString());
  hasTrace_ = true;
  errorText_.clear();
  savedNote_.clear();
  refreshSuggestions();
  buildPreview();
  if (!trac_.ok) {
    statusText_ = QStringLiteral("신호 형식이 올바르지 않습니다.");
  } else if (!trac_.found) {
    statusText_ = QStringLiteral("신호를 찾지 못했습니다: %1").arg(wanted);
  } else if (!trac_.warnings.empty()) {
    statusText_ = QStringLiteral("추적 완료 · 경고 %1건")
        .arg(static_cast<int>(trac_.warnings.size()));
  } else {
    statusText_ = QStringLiteral("추적 완료 · %1 ms")
        .arg(QString::number(trac_.elapsedMs, 'f', 2));
  }
  pushUi();
}

QVariantList StAppController::buildRows() const {
  QVariantList rows;
  auto add = [&rows](const QString& role,
                     const std::vector<sig::TraceNode>& nodes) {
    for (const sig::TraceNode& n : nodes) {
      QVariantMap m;
      m.insert("role", role);
      m.insert("instance", QString::fromStdString(n.instance));
      m.insert("module", QString::fromStdString(n.module));
      QString port = QString::fromStdString(n.port);
      if (!n.slice.empty()) {
        port += QStringLiteral(" ") + QString::fromStdString(n.slice);
      }
      m.insert("port", port);
      m.insert("fileLine", QString::fromStdString(n.file) + ":" +
                           QString::number(n.line));
      m.insert("note", QString::fromStdString(n.note));
      rows.push_back(m);
    }
  };
  add(QStringLiteral("DRIVER"), trac_.drivers);
  add(QStringLiteral("TOP IN"), trac_.topIns);
  add(QStringLiteral("LOAD"), trac_.loads);
  add(QStringLiteral("TOP OUT"), trac_.topOuts);
  return rows;
}

QString StAppController::signalText() const {
  if (!hasTrace_) { return QString(); }
  sig::SignalQuery q = sig::parseSignalQuery(trac_.request);
  QString text = QString::fromStdString(trac_.signal);
  if (!trac_.sliceText.empty()) {
    text += QStringLiteral(" ") + QString::fromStdString(trac_.sliceText);
  }
  if (trac_.width > 1) {
    text += QStringLiteral(" · %1-bit").arg(trac_.width);
  }
  return text;
}
