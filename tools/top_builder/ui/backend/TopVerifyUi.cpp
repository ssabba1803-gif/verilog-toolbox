#include <QDir>
#include <QUrl>
#include "backend/TopAppController.h"
#include "backend/TopVerifyUtil.h"

namespace verifyui {
namespace {

QString suggestedReportUrl(const QString& folder, const QString& topName) {
  if (folder.isEmpty()) { return QString(); }
  const QString base = topName.isEmpty() ? QStringLiteral("top") : topName;
  return QUrl::fromLocalFile(
      QDir(folder).filePath(base + ".verify.txt")).toString();
}

}  // namespace
}  // namespace verifyui

void TopAppController::fillVerifyUi(QVariantMap& map) const {
  const top::verify::VerifyResult& v = verifyResult_;
  QVariantList items;
  int passRows = 0;
  int failRows = 0;
  int manualRows = 0;
  int skipRows = 0;
  for (const top::verify::VerifyRow& row : v.rows) {
    if (top::verify::statusIsFail(row.status)) { ++failRows; }
    else if (row.status == top::verify::Status::Manual) { ++manualRows; }
    else if (row.status == top::verify::Status::Skip) { ++skipRows; }
    else { ++passRows; }
    if (verifyui::matchesFilter(row, verifyFilter_)) {
      items.append(verifyui::rowMap(row));
    }
  }
  QString badge = QStringLiteral("대기");
  if (v.ran && !v.fatalError.isEmpty()) { badge = "오류"; }
  else if (v.ran) { badge = "PASS"; }
  if (v.ran && v.fatalError.isEmpty() && v.failCount > 0) {
    badge = QString("실패 %1").arg(v.failCount);
  }
  if (v.ran && v.fatalError.isEmpty() && v.failCount == 0 &&
      v.warnCount() > 0) {
    badge = QString("경고 %1").arg(v.warnCount());
  }
  map.insert("verifyAfterBuild", verifyAfterBuild_);
  map.insert("verifyAvailable",
             last_.ok && !code_.isEmpty() && topNameError_.isEmpty());
  map.insert("verifyRan", v.ran);
  map.insert("verifyOk", v.ok);
  map.insert("verifyBadgeShort", badge);
  map.insert("verifyPassBits", v.passBits);
  map.insert("verifyFailCount", v.failCount);
  map.insert("verifyWarnCount", v.warnCount());
  map.insert("verifyManualCount", v.manualCount);
  map.insert("verifySkipCount", v.skipCount);
  map.insert("verifyElapsedMs", v.elapsedMs);
  map.insert("verifyCheckedBits", v.checkedBits);
  map.insert("verifyErrorText", v.fatalError);
  map.insert("verifySummary", v.ran ? verifyui::summaryLine(v) : QString());
  map.insert("verifyFilter", verifyFilter_);
  map.insert("verifyItems", items);
  map.insert("verifyAllRows", static_cast<int>(v.rows.size()));
  map.insert("verifyFailRows", failRows);
  map.insert("verifyManualRows", manualRows);
  map.insert("verifySkipRows", skipRows);
  map.insert("verifyPassRows", passRows);
  map.insert("suggestedVerifyUrl",
             verifyui::suggestedReportUrl(folderPath_, topName_));
}
