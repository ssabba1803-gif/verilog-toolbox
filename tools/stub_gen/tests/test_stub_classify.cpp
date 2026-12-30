#include <gtest/gtest.h>
#include <QString>
#include "stub_test_util.h"

namespace {
stub::StubDesign parsed(const char* name) {
  stub::StubDesign d;
  const QString text = stubtest::fixtureText(name);
  if (!stub::parseModule(text, d)) { return d; }
  stub::classifyDefaults(d);
  return d;
}
}  // namespace

TEST(StubClassify, ApbAndVideoDefaults) {
  const stub::StubDesign d = parsed("video_apb.v");
  ASSERT_TRUE(d.ok);
  EXPECT_EQ(d.autoClock, QString("clk"));
  EXPECT_EQ(d.autoReset, QString("rst_n"));
  EXPECT_TRUE(d.autoResetActiveLow);
  EXPECT_TRUE(d.apbDetected);
  EXPECT_EQ(stubtest::outputMode(d, "pready"), stub::Mode::One);
  EXPECT_EQ(stubtest::outputMode(d, "prdata"), stub::Mode::Zero);
  EXPECT_EQ(stubtest::outputMode(d, "pslverr"), stub::Mode::Zero);
  EXPECT_EQ(stubtest::outputMode(d, "status_o"), stub::Mode::Zero);
  EXPECT_EQ(stubtest::outputMode(d, "data_o"), stub::Mode::Ff1Clk);
  EXPECT_EQ(stubtest::outputSource(d, "data_o"), QString("data_i"));
  EXPECT_EQ(stubtest::outputMode(d, "de_o"), stub::Mode::Ff1Clk);
  EXPECT_EQ(stubtest::outputSource(d, "de_o"), QString("de_i"));
  EXPECT_EQ(stubtest::outputMode(d, "rgb_o"), stub::Mode::Ff1Clk);
  EXPECT_EQ(stubtest::outputSource(d, "rgb_o"), QString("rgb_i"));
  EXPECT_EQ(d.outputs.size(), 7);
}

TEST(StubClassify, ActiveHighResetWithoutVideo) {
  const stub::StubDesign d = parsed("simple_comb.v");
  ASSERT_TRUE(d.ok);
  EXPECT_EQ(d.autoClock, QString("clk"));
  EXPECT_EQ(d.autoReset, QString("rst"));
  EXPECT_FALSE(d.autoResetActiveLow);
  EXPECT_FALSE(d.apbDetected);
  EXPECT_EQ(stubtest::outputMode(d, "y"), stub::Mode::Zero);
  EXPECT_EQ(stubtest::outputMode(d, "bus_o"), stub::Mode::Zero);
}

TEST(StubClassify, PartnerNamingPatterns) {
  QVector<stub::Port> ports;
  stub::Port in;
  in.name = "pixel_in";
  in.dir = stub::Dir::Input;
  ports << in;
  stub::Port out;
  out.name = "pixel_out";
  out.dir = stub::Dir::Output;
  ports << out;
  stub::Port p2;
  p2.name = "o_de";
  p2.dir = stub::Dir::Output;
  ports << p2;
  stub::Port p3;
  p3.name = "i_de";
  p3.dir = stub::Dir::Input;
  ports << p3;
  EXPECT_EQ(stub::videoPartner("pixel_out", ports),
            QString("pixel_in"));
  EXPECT_EQ(stub::videoPartner("o_de", ports), QString("i_de"));
  EXPECT_EQ(stub::videoPartner("pready", ports), QString());
}
