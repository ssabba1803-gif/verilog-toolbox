#include <QTemporaryDir>
#include "TestHarness.h"
#include "progress_util.h"

namespace {
bool cancelOn(const std::vector<pgutil::Event>& ev,
              const std::string& trigger) {
  return pgutil::hasDetail(ev, trigger);
}
}  // namespace

HV_TEST(CancelDuringTraverse) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  pgutil::makeDesign(tmp.path(), 60);
  hv::ScanConfig cfg;
  cfg.inputs = {tmp.path().toStdString()};
  std::vector<pgutil::Event> ev;
  hv::ExtractCallbacks cb = pgutil::recorder(ev);
  cb.isCancelled = [&ev]() { return cancelOn(ev, "인스턴스 계층"); };
  const hv::HierarchyResult r = hv::extractHierarchy(cfg, cb);
  ctx.check(r.cancelled, "traverse stopped by cancel");
  ctx.check(!pgutil::hasDetail(ev, "포트 연결"), "connect skipped");
  ctx.check(ev.back().stage != 3, "no done event");
}

HV_TEST(CancelDuringConnect) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  pgutil::makeDesign(tmp.path(), 80);
  hv::ScanConfig cfg;
  cfg.inputs = {tmp.path().toStdString()};
  std::vector<pgutil::Event> ev;
  hv::ExtractCallbacks cb = pgutil::recorder(ev);
  cb.isCancelled = [&ev]() { return cancelOn(ev, "포트 연결"); };
  const hv::HierarchyResult r = hv::extractHierarchy(cfg, cb);
  ctx.check(r.cancelled, "connect stopped by cancel");
  ctx.check(!r.connectReady, "connectReady stays false");
  ctx.check(ev.back().stage != 3, "no done event");
}

HV_TEST(CancelRepeatedNoDangling) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  pgutil::makeDesign(tmp.path(), 320);
  hv::ScanConfig cfg;
  cfg.inputs = {tmp.path().toStdString()};
  for (int k = 0; k < 24; ++k) {
    std::vector<pgutil::Event> ev;
    hv::ExtractCallbacks cb = pgutil::recorder(ev);
    cb.isCancelled = [&ev, k]() {
      return static_cast<int>(ev.size()) >= (k % 5) + 1;
    };
    const hv::HierarchyResult r = hv::extractHierarchy(cfg, cb);
    ctx.check(r.cancelled, "iteration cancelled cleanly");
  }
  std::vector<pgutil::Event> ev;
  hv::ExtractCallbacks cb = pgutil::recorder(ev);
  const hv::HierarchyResult ok = hv::extractHierarchy(cfg, cb);
  ctx.check(ok.ok && ok.nodes.size() == 321, "normal run after cancels");
}
