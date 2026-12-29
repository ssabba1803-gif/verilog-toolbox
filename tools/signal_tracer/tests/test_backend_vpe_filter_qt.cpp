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
  en.checkInfo.fileBase = "top.v";
  m.setPorts({clk, dout, sda, aa, en});
  QCOMPARE(m.totalCount(), 5);
  QCOMPARE(m.abnormalCount(), 1);
  QCOMPARE(m.normalCount(), 4);
  QCOMPARE(m.inputCount(), 3);
  QCOMPARE(m.outputCount(), 1);
  QCOMPARE(m.inoutCount(), 1);
  QCOMPARE(m.visibleCount(), 5);
  QCOMPARE(m.issues().size(), 1);
  QCOMPARE(m.issues()[0].toMap().value("index").toInt(), 4);
  QCOMPARE(m.issues()[0].toMap().value("name").toString(),
           QStringLiteral("en"));
  QCOMPARE(m.issues()[0].toMap().value("file").toString(),
           QStringLiteral("top.v"));
  m.setDirectionFilter("input");
  QCOMPARE(m.visibleCount(), 3);
  m.setCategoryFilter("abnormal");
  QCOMPARE(m.visibleCount(), 1);
  QCOMPARE(m.sourceRow(0), 4);
  m.setDirectionFilter("all");
  m.setCategoryFilter("normal");
  QCOMPARE(m.visibleCount(), 4);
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
