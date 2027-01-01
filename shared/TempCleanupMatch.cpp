#include "TempCleanupMatch.h"
#include <QLatin1Char>
#include <QLatin1String>
#include <QStringList>

namespace toolbox {
namespace tempcleanup {
namespace {

const char* const kPreviewDirPrefixes[] = {
    "verilog-toolbox-st-", "verilog-toolbox-top-",
    "verilog-toolbox-vpe-", "verilog_toolbox_tb_"};

bool allDigits(const QString& s) {
  if (s.isEmpty()) { return false; }
  for (const QChar c : s) {
    if (!c.isDigit()) { return false; }
  }
  return true;
}

}  // namespace

bool previewDirPid(const QString& name, qint64* pid) {
  for (const char* prefix : kPreviewDirPrefixes) {
    const QString p = QLatin1String(prefix);
    if (!name.startsWith(p)) { continue; }
    const QString tail = name.mid(p.size());
    if (!allDigits(tail)) { return false; }
    *pid = tail.toLongLong();
    return true;
  }
  return false;
}

bool hierStageDirPid(const QString& name, qint64* pid) {
  const QString prefix = QStringLiteral("vt_hier_");
  if (!name.startsWith(prefix)) { return false; }
  const QString tail = name.mid(prefix.size());
  const int cut = static_cast<int>(tail.indexOf(QLatin1Char('_')));
  if (cut <= 0) { return false; }
  const QString stamp = tail.left(cut);
  const QString num = tail.mid(cut + 1);
  if (!allDigits(stamp) || !allDigits(num)) { return false; }
  *pid = num.toLongLong();
  return true;
}

bool tempDirPid(const QString& name, qint64* pid) {
  return previewDirPid(name, pid) || hierStageDirPid(name, pid);
}

bool isSharedWorkDir(const QString& name) {
  return name == QLatin1String("verilog-port-extractor");
}

bool workDirPid(const QString& name, qint64* pid) {
  const QStringList parts = name.split(QLatin1Char('_'));
  if (parts.size() != 6 || parts[0] != QLatin1String("vpe")) { return false; }
  for (int i = 1; i <= 4; ++i) {
    if (!allDigits(parts[i])) { return false; }
  }
  if (parts[5].isEmpty()) { return false; }
  *pid = parts[4].toLongLong();
  return true;
}

bool isTempFileName(const QString& name) {
  const bool tmp = name.startsWith(QLatin1String(".topbuilder_")) &&
      name.endsWith(QLatin1String(".tmp"));
  const bool edit = name.startsWith(QLatin1String("top_edit_")) &&
      name.endsWith(QLatin1String(".xlsx"));
  const bool pptx = name.startsWith(QLatin1String("vt_st_")) &&
      name.endsWith(QLatin1String(".pptx"));
  const bool copyX = name.startsWith(QLatin1String("top_builder_")) &&
      name.endsWith(QLatin1String(".xlsx"));
  const bool hierX = name.startsWith(QLatin1String("vt_hier_")) &&
      name.endsWith(QLatin1String(".xlsx"));
  return tmp || edit || pptx || copyX || hierX;
}

}  // namespace tempcleanup
}  // namespace toolbox
