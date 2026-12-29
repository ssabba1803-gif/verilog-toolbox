#include <gtest/gtest.h>
#include "SimTools.h"

TEST(SimToolsShared, LocateIsConsistent) {
  const toolbox::SimTools t = toolbox::locateSimTools();
  if (!t.ok) {
    EXPECT_TRUE(t.iverilog.isEmpty() || t.vvp.isEmpty());
  } else {
    EXPECT_TRUE(t.iverilog.contains("iverilog"));
    EXPECT_TRUE(t.vvp.contains("vvp"));
  }
  if (t.hasVerilator) { EXPECT_TRUE(t.verilator.contains("verilator")); }
}

TEST(SimToolsShared, MissingToolsMessageAndEmptyProgram) {
  const QString msg = toolbox::missingToolsMessage();
  EXPECT_TRUE(msg.contains("Icarus Verilog(iverilog/vvp)"));
  EXPECT_TRUE(msg.contains("OSS CAD Suite"));
  const toolbox::SimProcResult r =
      toolbox::runSimProcess(QString(), {"-V"}, QString(), 1000);
  EXPECT_FALSE(r.started);
  EXPECT_FALSE(r.ok);
}
