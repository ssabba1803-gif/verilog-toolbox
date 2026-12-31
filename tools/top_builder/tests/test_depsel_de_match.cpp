#include <gtest/gtest.h>
#include <QString>
#include <QStringList>
#include <QVector>
#include "generator/DePselDiagram.h"
#include "test_util.h"

namespace {

// 신호 이름 topNet 하나만 가진 src→dst 연결을 만들어 DE로 잡히는지 본다.
top::DePselDiagram scanOne(const QString& topNet) {
  QVector<top::SourceError> er;
  QVector<top::InputRow> src = {
      testutil::makeRow(2, "output", "1", "sig_o", topNet, "wire")};
  QVector<top::InputRow> dst = {
      testutil::makeRow(2, "input", "1", "sig_i", topNet, "wire")};
  return top::buildDePselDiagram(
      {testutil::makeModule(1, "src", src, er),
       testutil::makeModule(2, "dst", dst, er)});
}

QVector<top::ModuleSource> oneConst(const QString& signal) {
  QVector<top::SourceError> er;
  QVector<top::InputRow> rows = {
      testutil::makeRow(2, "input", "1", signal, "1'b0", "const")};
  return {testutil::makeModule(1, "src", rows, er)};
}

}  // namespace

TEST(DePselDeMatch, TokenDeNamesAreMatched) {
  const QStringList names = {
      "de", "DE", "De", "de_in", "de_out", "de_i", "de_o", "de_1",
      "de_valid", "de_lay", "aa_de", "i_de", "o_de", "data_de", "v_de",
      "tx_de", "aa_de_out", "i_de_0", "ch0_de_in", "de0", "de1",
      "i_de0", "o_de1"};
  for (const QString& n : names) {
    const top::DePselDiagram dg = scanOne(n);
    EXPECT_EQ(dg.deSignals, 1) << n.toStdString();
    ASSERT_EQ(dg.links.size(), 1) << n.toStdString();
    EXPECT_TRUE(dg.links.at(0).de) << n.toStdString();
    EXPECT_EQ(dg.links.at(0).name, n);
  }
}

TEST(DePselDeMatch, NamesWithDeInsideWordAreNotMatched) {
  const QStringList names = {
      "delay", "delay_cnt", "delay_en", "mode", "mode_sel", "code",
      "decode", "video", "video_data", "ide", "node", "order", "ready",
      "ader", "model", "pixel_delay", "depth", "index", "header",
      "border", "ladder", "fade", "shade", "wide", "stride"};
  for (const QString& n : names) {
    const top::DePselDiagram dg = scanOne(n);
    EXPECT_TRUE(dg.empty()) << n.toStdString();
    EXPECT_EQ(dg.deSignals, 0) << n.toStdString();
    EXPECT_EQ(dg.apbSignals, 0) << n.toStdString();
  }
}

TEST(DePselDeMatch, SignalColumnUsesSameTokenRule) {
  QVector<top::SourceError> er;
  QVector<top::InputRow> rows = {
      testutil::makeRow(2, "output", "1", "delay_o", "dly_out", "wire"),
      testutil::makeRow(3, "output", "1", "de_o", "dat_en", "wire")};
  QVector<top::InputRow> dst = {
      testutil::makeRow(2, "input", "1", "de_i", "dat_en", "wire"),
      testutil::makeRow(3, "input", "1", "delay_i", "dly_out", "wire")};
  const top::DePselDiagram dg = top::buildDePselDiagram(
      {testutil::makeModule(1, "src", rows, er),
       testutil::makeModule(2, "dst", dst, er)});
  ASSERT_EQ(dg.links.size(), 1);
  EXPECT_EQ(dg.links.at(0).name, QString("dat_en"));
}

TEST(DePselDeMatch, ConstPortOnlyMatchedWhenTokenDe) {
  const top::DePselDiagram dly = top::buildDePselDiagram(oneConst("delay_en"));
  EXPECT_TRUE(dly.empty());
  EXPECT_EQ(dly.unconnCount, 0);
  const top::DePselDiagram de = top::buildDePselDiagram(oneConst("de_cfg"));
  EXPECT_EQ(de.unconnCount, 1);
  ASSERT_EQ(de.unconnected.size(), 1);
  EXPECT_TRUE(de.unconnected.at(0).contains("de_cfg"));
}
