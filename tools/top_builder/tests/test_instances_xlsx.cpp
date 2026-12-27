#include <gtest/gtest.h>
#include "builder/TopBuilder.h"
#include "inst_util.h"
#include "test_util.h"

namespace {
QString fixture(const char* name) {
  return QString::fromUtf8(TOP_FIXTURE_DIR) + "/" + name;
}
}  // namespace

TEST(InstancesXlsx, DuplicatedModuleBuildsTwoInstances) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  top::InstanceOptions opt;
  opt.count = 2;
  QMap<QString, top::InstanceOptions> opts;
  opts.insert("su10_mon.xlsx", opt);
  const top::BuildResult res =
      top::buildFromFolder(fixture("basic"), "top", false, opts);
  ASSERT_TRUE(res.ok) << res.errors.first().toText().toStdString();
  EXPECT_EQ(res.instanceCount, 4);
  EXPECT_TRUE(res.code.contains("mon u_su10_mon_0 ("));
  EXPECT_TRUE(res.code.contains("mon u_su10_mon_1 ("));
  EXPECT_EQ(res.code.count("// Source files: su1_src.xlsx, su2_dst.xlsx, "
                           "su10_mon.xlsx"), 1);
  EXPECT_TRUE(res.code.contains("mon (u_su10_mon_0), "
                                "mon (u_su10_mon_1)"));
#endif
}

TEST(InstancesXlsx, CustomInstanceNamesFlowThrough) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  top::InstanceOptions opt;
  opt.count = 2;
  opt.names = {"mon_a", "mon_b"};
  QMap<QString, top::InstanceOptions> opts;
  opts.insert("su10_mon.xlsx", opt);
  const top::BuildResult res =
      top::buildFromFolder(fixture("basic"), "top", false, opts);
  ASSERT_TRUE(res.ok) << res.errors.first().toText().toStdString();
  EXPECT_TRUE(res.code.contains("mon mon_a ("));
  EXPECT_TRUE(res.code.contains("mon mon_b ("));
#endif
}

TEST(InstancesXlsx, BadInstanceNameBlocksBuildAsSettings) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  top::InstanceOptions opt;
  opt.count = 2;
  opt.names = {"1bad", "ok"};
  QMap<QString, top::InstanceOptions> opts;
  opts.insert("su10_mon.xlsx", opt);
  const top::BuildResult res =
      top::buildFromFolder(fixture("basic"), "top", false, opts);
  EXPECT_FALSE(res.ok);
  EXPECT_TRUE(instutil::hasSettingsError(res.errors,
                                         "올바른 Verilog 식별자"));
  bool badge = false;
  for (const top::SourceError& e : res.errors) {
    if (e.toText().contains("[설정 확인]")) { badge = true; }
  }
  EXPECT_TRUE(badge);
#endif
}

TEST(InstancesXlsx, TopNameClashWithExpandedInstanceIsSettings) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  top::InstanceOptions opt;
  opt.count = 2;
  QMap<QString, top::InstanceOptions> opts;
  opts.insert("su10_mon.xlsx", opt);
  const top::BuildResult res =
      top::buildFromFolder(fixture("basic"), "u_su10_mon_1", false, opts);
  EXPECT_FALSE(res.ok);
  EXPECT_TRUE(instutil::hasSettingsError(res.errors, "인스턴스 이름"));
  EXPECT_TRUE(res.errors.first().toText().contains("[설정 확인]"));
#endif
}
