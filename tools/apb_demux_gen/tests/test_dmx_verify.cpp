#include <gtest/gtest.h>
#include <QTemporaryDir>
#include "SimTools.h"
#include "api/DemuxBuilder.h"
#include "dmx_test_util.h"
#include "exporter/OutputWriter.h"
#include "sim/StaticCheck.h"
#include "sim/TbGen.h"
#include "sim/VerifyRunner.h"

namespace {

apb_demux::DemuxResult buildDmx(const QVector<apb_demux::RawRow>& rows) {
  apb_demux::DemuxResult res;
  apb_demux::buildFromRaw(rows, res);
  return res;
}

QVector<apb_demux::Row> groupOf(const apb_demux::DemuxResult& res,
                                const QString& sub) {
  QVector<apb_demux::Row> out;
  for (int idx : res.groups.value(sub)) { out.append(res.rows.at(idx)); }
  return out;
}

}  // namespace

TEST(DmxTb, UnmappedAddressPlan) {
  const auto res = buildDmx(
      {apb_demux_test::mkRow(2, "EDGE", "AA", "0x0000", "0x0000"),
       apb_demux_test::mkRow(3, "EDGE", "AB", "0x0001", "0x00FF"),
       apb_demux_test::mkRow(4, "EDGE", "AC", "0xFFFE", "0xFFFF")});
  ASSERT_TRUE(res.ok) << res.errorText().toStdString();
  const auto un = apb_demux::collectUnmappedAddresses(groupOf(res, "EDGE"));
  EXPECT_EQ(un, (QVector<quint16>{0x0100, 0xFFFD}));
  const auto one = buildDmx(
      {apb_demux_test::mkRow(2, "ONE", "SOLO", "0x1234", "0x1234")});
  const auto unOne =
      apb_demux::collectUnmappedAddresses(groupOf(one, "ONE"));
  EXPECT_EQ(unOne,
            (QVector<quint16>{0x0000, 0x1233, 0x1235, 0xFFFF}));
  const auto full = buildDmx(
      {apb_demux_test::mkRow(2, "FULL", "ALLREG", "0x0000", "0xFFFF")});
  EXPECT_TRUE(apb_demux::collectUnmappedAddresses(
      groupOf(full, "FULL")).isEmpty());
}

TEST(DmxTb, TestbenchTextHasEveryCheck) {
  const auto res = buildDmx(
      {apb_demux_test::mkRow(2, "EDGE", "AA", "0x0000", "0x0000"),
       apb_demux_test::mkRow(3, "EDGE", "AB", "0x0001", "0x00FF"),
       apb_demux_test::mkRow(4, "EDGE", "AC", "0xFFFE", "0xFFFF")});
  ASSERT_TRUE(res.ok);
  const auto rows = groupOf(res, "EDGE");
  const QString tb = apb_demux::buildTestbench(res.modules.at(0), rows);
  EXPECT_TRUE(tb.contains(QStringLiteral("module tb_apb_demux_EDGE;")));
  EXPECT_TRUE(tb.contains(QStringLiteral("check_sel(16'h0000, 3'b001)")));
  EXPECT_TRUE(tb.contains(QStringLiteral("check_sel(16'hFFFF, 3'b100)")));
  EXPECT_TRUE(tb.contains(QStringLiteral("check_resp(16'h0000, 3'b001, "
                                        "32'hA5A50001, 1'b0, 1'b1);")));
  EXPECT_TRUE(tb.contains(QStringLiteral("check_resp(16'hFFFF, 3'b100, "
                                        "32'h5A5A0003, 1'b1, 1'b0);")));
  EXPECT_TRUE(tb.contains(QStringLiteral("check_unmapped(16'h0100);")));
  EXPECT_TRUE(tb.contains(QStringLiteral("check_unmapped(16'hFFFD);")));
  EXPECT_TRUE(tb.contains(QStringLiteral("check_nosel(16'h0001);")));
  EXPECT_TRUE(tb.contains(QStringLiteral("RESULT: PASS")));
}

TEST(DmxTb, StaticConsistencyDetectsMismatch) {
  auto res = buildDmx(apb_demux::templateSampleRows());
  ASSERT_TRUE(res.ok);
  EXPECT_TRUE(apb_demux::staticConsistencyProblems(res).isEmpty());
  res.globalDefine.remove(QStringLiteral("`define APB_AAA_END"));
  const QStringList probs = apb_demux::staticConsistencyProblems(res);
  EXPECT_FALSE(probs.isEmpty());
  auto broken = buildDmx(apb_demux::templateSampleRows());
  broken.modules[0].verilog.replace(QStringLiteral("PSEL_AAA"), "PSEL_X");
  EXPECT_FALSE(apb_demux::staticConsistencyProblems(broken).isEmpty());
}

TEST(DmxVerify, FullVerifyTemplateDesign) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  auto res = buildDmx(apb_demux::templateSampleRows());
  ASSERT_TRUE(res.ok) << res.errorText().toStdString();
  const apb_demux::VerifyReport rep =
      apb_demux::runFullVerify(res, dir.path());
  EXPECT_TRUE(rep.ok) << rep.log.toStdString();
  EXPECT_GE(rep.staticPass, 1);
  const toolbox::SimTools tools = toolbox::locateSimTools();
  if (tools.ok && tools.hasVerilator) {
    EXPECT_EQ(rep.staticPass, 1 + 8 * 2);
    EXPECT_EQ(rep.dynamicPass, 8);
    EXPECT_GT(rep.checkCount, 80);
    EXPECT_EQ(rep.cases.size(), 1 + (res.modules.size() + 1) * 4);
  }
}

TEST(DmxVerify, FullVerifyEdgeDesign) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const auto res = buildDmx(
      {apb_demux_test::mkRow(2, "EDGE", "AA", "0x0000", "0x0000"),
       apb_demux_test::mkRow(3, "EDGE", "AB", "0x0001", "0x00FF"),
       apb_demux_test::mkRow(4, "EDGE", "AC", "0xFFFE", "0xFFFF"),
       apb_demux_test::mkRow(5, "ONE", "SOLO", "0x1234", "0x1234")});
  ASSERT_TRUE(res.ok) << res.errorText().toStdString();
  const apb_demux::VerifyReport rep =
      apb_demux::runFullVerify(res, dir.path());
  EXPECT_TRUE(rep.ok) << rep.log.toStdString();
  const toolbox::SimTools tools = toolbox::locateSimTools();
  if (tools.ok) { EXPECT_EQ(rep.dynamicPass, 3); }
}

TEST(DmxVerify, SimOutputIsCapped) {
  const toolbox::SimTools tools = toolbox::locateSimTools();
  if (!tools.ok) { GTEST_SKIP() << "iverilog/vvp 없음"; }
  QTemporaryDir dir;
  const QString tb = dir.filePath(QStringLiteral("big.v"));
  QFile f(tb);
  ASSERT_TRUE(f.open(QIODevice::WriteOnly));
  f.write("module big; integer i; initial begin for (i=0;i<200000;i=i+1) "
          "$display(\"line %0d padding text\", i); $finish; end endmodule\n");
  f.close();
  const QString vvp = dir.filePath(QStringLiteral("big.vvp"));
  const auto c = toolbox::runSimProcess(tools.iverilog, {"-o", vvp, tb},
                                        dir.path(), 60000);
  ASSERT_TRUE(c.ok) << c.output.toStdString();
  const auto r = toolbox::runSimProcess(tools.vvp, {vvp}, dir.path(), 60000);
  EXPECT_TRUE(r.ok);
  EXPECT_TRUE(r.output.contains(QStringLiteral("생략")));
  EXPECT_LT(r.output.size(), 1200000);
}
