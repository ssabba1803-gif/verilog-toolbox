#include <QTemporaryDir>
#include "TestHarness.h"
#include "progress_util.h"

namespace {
bool cancelOn(const std::vector<pgutil::Event>& ev,
              const std::string& trigger) {
  return pgutil::hasDetail(ev, trigger);
}
}  // namespace

HV_TEST(CancelBeforeStart) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  pgutil::makeDesign(tmp.path(), 20);
  hv::ScanConfig cfg;
  cfg.inputs = {tmp.path().toStdString()};
  std::vector<pgutil::Event> ev;
  hv::ExtractCallbacks cb = pgutil::recorder(ev);
  cb.isCancelled = []() { return true; };
  const hv::HierarchyResult r = hv::extractHierarchy(cfg, cb);
  ctx.check(r.cancelled, "cancelled immediately");
  ctx.check(!r.ok, "no result when cancelled");
  ctx.check(!pgutil::hasDetail(ev, "문법 분석"), "slang never ran");
  ctx.check(ev.back().stage == 0, "only scan stage seen");
}

HV_TEST(CancelDuringScan) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  pgutil::makeDesign(tmp.path(), 300);  // 256개 항목 뒤 취소 확인에 걸린다
  hv::ScanConfig cfg;
  cfg.inputs = {tmp.path().toStdString()};
  std::vector<pgutil::Event> ev;
  hv::ExtractCallbacks cb = pgutil::recorder(ev);
  cb.isCancelled = [&ev]() { return !ev.empty(); };
  const hv::HierarchyResult r = hv::extractHierarchy(cfg, cb);
  ctx.check(r.cancelled, "scan loop stopped by cancel");
  ctx.check(!pgutil::hasDetail(ev, "문법 분석"), "parse skipped");
}

HV_TEST(CancelDuringParse) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  pgutil::makeDesign(tmp.path(), 60);
  hv::ScanConfig cfg;
  cfg.inputs = {tmp.path().toStdString()};
  std::vector<pgutil::Event> ev;
  hv::ExtractCallbacks cb = pgutil::recorder(ev);
  cb.isCancelled = [&ev]() { return cancelOn(ev, "문법 분석"); };
  const hv::HierarchyResult r = hv::extractHierarchy(cfg, cb);
  ctx.check(r.cancelled, "cancelled after parse");
  ctx.check(!pgutil::hasDetail(ev, "인스턴스 계층"), "no index events");
  ctx.check(ev.back().stage != 3, "no done event");
}
