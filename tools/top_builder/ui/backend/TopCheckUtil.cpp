#include "backend/TopCheckUtil.h"
#include "validator/ConnectionCheck.h"

namespace checkui {
namespace {

bool matchesFilter(const top::ConnectionIssue& i, const QString& filter) {
  if (filter == "unconnected") { return i.unconnected; }
  if (filter == "error") { return !i.unconnected; }
  return true;
}

QVariantMap issueToMap(const top::ConnectionIssue& issue) {
  QVariantMap m;
  m.insert("file", issue.file);
  m.insert("row", issue.row);
  m.insert("signal", issue.signal);
  m.insert("direction", issue.direction);
  m.insert("bitDepth", issue.bitDepth);
  m.insert("topNet", issue.topNet);
  m.insert("topType", issue.topType);
  m.insert("unconnected", issue.unconnected);
  m.insert("edited", issue.edited);
  m.insert("where", QString("%1 · %2행").arg(issue.file).arg(issue.row));
  m.insert("portText", QString("%1 [%2 %3]").arg(issue.signal,
              issue.direction, issue.bitDepth));
  const QString badge = issue.unconnected ? QStringLiteral("미연결")
                                          : issue.badges.join(" ");
  m.insert("badge", badge);
  m.insert("causeText", issue.causes.join("\n"));
  m.insert("actionText", issue.actions.join("\n"));
  return m;
}

QString findSignal(const top::BuildResult& last, const QString& file,
                   int row) {
  for (const top::ModuleSource& def : last.sources) {
    if (def.fileName != file) { continue; }
    for (const top::InputRow& r : def.rows) {
      if (r.excelRow == row) { return r.signal; }
    }
  }
  return QString();
}

}  // namespace

QVariantList issuesToVariant(const top::BuildResult& last,
                             const QString& filter) {
  const top::ConnectionSummary sum = top::checkConnections(last);
  QVariantList items;
  for (const top::ConnectionIssue& i : sum.issues) {
    if (!matchesFilter(i, filter)) { continue; }
    items.append(issueToMap(i));
  }
  return items;
}

QVariantList editedRowsToVariant(const top::RowEditMap& edits,
                                 const top::BuildResult& last) {
  QVariantList list;
  for (auto it = edits.constBegin(); it != edits.constEnd(); ++it) {
    for (auto rit = it.value().constBegin(); rit != it.value().constEnd();
         ++rit) {
      QVariantMap m;
      m.insert("file", it.key());
      m.insert("row", rit.key());
      m.insert("signal", findSignal(last, it.key(), rit.key()));
      m.insert("origNet", rit.value().origNet);
      m.insert("newNet", rit.value().topNet);
      m.insert("origType", rit.value().origType);
      m.insert("newType", rit.value().topType);
      list.append(m);
    }
  }
  return list;
}

}  // namespace checkui
