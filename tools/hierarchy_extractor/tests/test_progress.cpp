#include <QTemporaryDir>
#include <algorithm>
#include "TestHarness.h"
#include "progress_util.h"

HV_TEST(ProgressEventsInOrder) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  pgutil::makeDesign(tmp.path(), 220);
  hv::ScanConfig cfg;
  cfg.inputs = {tmp.path().toStdString()};
  std::vector<pgutil::Event> ev;
  hv::ExtractCallbacks cb = pgutil::recorder(ev);
  const hv::HierarchyResult r = hv::extractHierarchy(cfg, cb);
  ctx.check(r.ok && r.selectedTop == "top", "ok top");
  ctx.check(r.nodes.size() == 221, "221 instances");
  ctx.check(r.connectReady, "connect ready");
  ctx.check(!ev.empty(), "events arrived");
  ctx.check(ev.front().stage == 0, "first stage is scan");
  int last = -1;
  bool ordered = true;
  for (const pgutil::Event& e : ev) {
    if (e.stage < last) { ordered = false; }
    last = e.stage;
  }
  ctx.check(ordered, "stages never go backward");
  int maxFound = 0;
  for (const pgutil::Event& e : ev) {
    if (e.stage == 0) { maxFound = std::max(maxFound, e.filesFound); }
  }
  ctx.check(maxFound >= 221, "scan counted 221 files");
  ctx.check(pgutil::hasDetail(ev, "문법 분석"), "parse detail present");
  ctx.check(pgutil::hasDetail(ev, "인스턴스 계층"), "traverse detail");
  ctx.check(pgutil::hasDetail(ev, "포트 연결"), "connect detail");
  ctx.check(ev.back().stage == 3, "last event is done");
  ctx.check(ev.back().moduleCount == 221, "done moduleCount 221");
  ctx.check(ev.back().instanceCount == 221, "done instanceCount 221");
  ctx.check(ev.back().signalCount > 0, "done signalCount > 0");
  ctx.check(ev.back().elapsedMs > 0.0, "done elapsedMs > 0");
}

HV_TEST(ProgressSkipConnections) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  pgutil::makeDesign(tmp.path(), 30);
  hv::ScanConfig cfg;
  cfg.inputs = {tmp.path().toStdString()};
  cfg.collectConnections = false;
  std::vector<pgutil::Event> ev;
  hv::ExtractCallbacks cb = pgutil::recorder(ev);
  const hv::HierarchyResult r = hv::extractHierarchy(cfg, cb);
  ctx.check(r.ok && r.nodes.size() == 31, "hierarchy only ok");
  ctx.check(!r.connectReady, "connectReady false when skipped");
  ctx.check(r.connect.nets.empty(), "no nets collected");
  ctx.check(!pgutil::hasDetail(ev, "포트 연결"), "no connect phase event");
  ctx.check(ev.back().stage == 3, "done still reported");
}

HV_TEST(ProgressDefaultApiUntouched) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  pgutil::makeDesign(tmp.path(), 12);
  hv::ScanConfig cfg;
  cfg.inputs = {tmp.path().toStdString()};
  const hv::HierarchyResult r = hv::extractHierarchy(cfg);
  ctx.check(r.ok && r.nodes.size() == 13, "plain api works");
  ctx.check(r.connectReady, "plain api collects connections");
  ctx.check(!r.cancelled, "not cancelled");
}
