#include "PortCheckLabel.h"

bool portHasIssue(const vpe::PortInfo& p) {
  if (!p.checkNote.empty()) { return true; }
  if (!p.warning.empty()) { return true; }
  return !p.widthKnown;
}

QString portCheckLabel(const vpe::PortInfo& p) {
  const vpe::TopCheckInfo& c = p.checkInfo;
  if (c.line <= 0) { return QString::fromStdString(p.checkNote); }
  QString kind = QStringLiteral("점검");
  if (c.kind == "assign") { kind = QStringLiteral("assign 구동"); }
  if (c.kind == "ff") { kind = QStringLiteral("FF 구동"); }
  if (c.kind == "comb") { kind = QStringLiteral("comb 구동"); }
  if (c.kind == "read") { kind = QStringLiteral("로직 입력"); }
  QString loc;
  if (!c.topFile && !c.fileBase.empty()) {
    loc = QString::fromStdString(c.fileBase) + QStringLiteral(" ");
  }
  loc += QString::number(c.line);
  if (c.endLine > c.line) {
    loc += QStringLiteral("~") + QString::number(c.endLine);
  }
  loc += QStringLiteral("행");
  return kind + QStringLiteral(" · ") + loc;
}
