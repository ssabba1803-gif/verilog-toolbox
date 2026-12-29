#include <QtTest>
#include <QString>
#include "backend/PreviewModel.h"
#include "backend_qt_tests.h"

namespace {
vpe::PortInfo mk(const QString& name, const QString& dir) {
  vpe::PortInfo p;
  p.name = name.toStdString();
  p.direction = dir.toStdString();
  p.widthKnown = true;
  p.bitDepth = 1;
  return p;
}
}  // namespace

void BackendQtTest::previewFilterAndCounts() {
  PreviewModel m;
  vpe::PortInfo clk = mk("clk", "input");
  clk.topNetName = "sys_clk";
  vpe::PortInfo dout = mk("data_out", "output");
  dout.topNetName = "data[7:0]";
  vpe::PortInfo sda = mk("i2c_sda", "inout");
  vpe::PortInfo aa = mk("aa", "input");
  aa.topType = "concat";
  vpe::PortInfo en = mk("en", "input");
  en.checkNote = "점검해 보세요: assign L28";
  en.checkInfo.kind = "assign";
  en.checkInfo.line = 28;
  en.checkInfo.endLine = 28;
  m.setPorts({clk, dout, sda, aa, en});
  QCOMPARE(m.totalCount(), 5);
  QCOMPARE(m.concatCount(), 1);
  QCOMPARE(m.checkCount(), 1);
  QCOMPARE(m.normalCount(), 3);
  QCOMPARE(m.visibleCount(), 5);
  m.setDirectionFilter("input");
  QCOMPARE(m.visibleCount(), 3);
  m.setCategoryFilter("check");
  QCOMPARE(m.visibleCount(), 1);
  QCOMPARE(m.sourceRow(0), 4);
  m.setDirectionFilter("all");
  m.setCategoryFilter("concat");
  QCOMPARE(m.visibleCount(), 1);
  QCOMPARE(m.sourceRow(0), 3);
  m.setCategoryFilter("normal");
  QCOMPARE(m.visibleCount(), 3);
  m.setCategoryFilter("all");
  m.setSearch("SYS_CLK");
  QCOMPARE(m.visibleCount(), 1);
  QCOMPARE(m.sourceRow(0), 0);
  m.setSearch("data");
  QCOMPARE(m.visibleCount(), 1);
  QCOMPARE(m.sourceRow(0), 1);
  m.setSearch("");
  QCOMPARE(m.visibleCount(), 5);
  QCOMPARE(m.portAt(-1), nullptr);
}
