#include "validator/ConnectionCheck.h"
#include "ErrorHint.h"

namespace top {
namespace {

bool concatHasRows(const ModuleSource& def, const InputRow& row) {
  for (const ConcatRow& c : def.concatRows) {
    if (c.port == row.signal) { return true; }
  }
  return false;
}

void collectErrors(const BuildResult& res, const QString& file, int row,
                   ConnectionIssue& issue, bool& hasErr) {
  for (const SourceError& e : res.errors) {
    if (e.row != row || e.file != file) { continue; }
    hasErr = true;
    issue.badges << toolbox::errorBadge(e.target);
    issue.causes << e.cause;
    issue.actions << e.action;
  }
}

}  // namespace

ConnectionSummary checkConnections(const BuildResult& res) {
  ConnectionSummary out;
  for (const ModuleSource& def : res.sources) {
    for (const InputRow& row : def.rows) {
      ConnectionIssue issue;
      issue.file = def.fileName;
      issue.row = row.excelRow;
      issue.moduleName = def.moduleName;
      issue.direction = row.direction;
      issue.bitDepth = row.bitDepth;
      issue.signal = row.signal;
      issue.topNet = row.topNet;
      issue.topType = row.topType;
      issue.edited = row.edited;
      bool hasErr = false;
      collectErrors(res, def.fileName, row.excelRow, issue, hasErr);
      const bool concatMissing =
          row.isConcat && !concatHasRows(def, row);
      issue.unconnected =
          row.topNet.trimmed().isEmpty() || concatMissing;
      if (!issue.unconnected && !hasErr) { continue; }
      if (issue.unconnected) { out.unconnected += 1; }
      else { out.errors += 1; }
      out.issues.append(issue);
    }
  }
  return out;
}

}  // namespace top
