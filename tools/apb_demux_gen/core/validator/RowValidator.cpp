#include "validator/RowValidator.h"
#include "validator/DuplicateCheck.h"
#include "validator/OverlapCheck.h"
#include "validator/RowChecks.h"
#include "validator/SubTopRules.h"

namespace apb_demux {
namespace {

Issue emptyRowsIssue() {
  Issue e;
  e.message = QStringLiteral("데이터 행이 없습니다 (생성 차단)");
  e.cause = QStringLiteral("2행부터 SubTop·Algorithm·BASE·END가 든 행이 "
                           "없습니다.");
  e.action = QStringLiteral("[Excel 템플릿 다운로드] 양식처럼 2행부터 행을 "
                            "채우세요.");
  return e;
}

}  // namespace

bool validateRows(const QVector<RawRow>& raw, DemuxResult& res) {
  res.rows.clear();
  res.issues.clear();
  res.globalDefine.clear();
  res.topVerilog.clear();
  res.modules.clear();
  res.subTops.clear();
  res.groups.clear();
  for (const RawRow& rr : raw) { res.rows.append(vdetail::makeRow(rr)); }
  for (int i = 0; i < res.rows.size(); ++i) {
    vdetail::checkRowFields(res, i);
  }
  markDuplicates(res);
  subrules::checkSubTopCase(res);
  subrules::checkAllTargets(res);
  subrules::buildExpandedGroups(res);
  markOverlaps(res);
  if (res.rows.isEmpty()) { res.issues.append(emptyRowsIssue()); }
  res.ok = !res.rows.isEmpty() && res.errorCount() == 0;
  return res.ok;
}

}  // namespace apb_demux
