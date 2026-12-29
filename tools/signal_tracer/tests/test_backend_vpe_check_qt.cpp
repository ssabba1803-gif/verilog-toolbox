#include <QtTest>
#include <QString>
#include "backend/PortCheckLabel.h"
#include "backend/PreviewModel.h"
#include "backend_qt_tests.h"

namespace {
vpe::PortInfo checkPort(const std::string& kind, int line, int endLine) {
  vpe::PortInfo p;
  p.name = "en";
  p.direction = "input";
  p.widthKnown = true;
  p.bitDepth = 1;
  p.checkNote = "점검해 보세요: ...";
  p.checkInfo.kind = kind;
  p.checkInfo.line = line;
  p.checkInfo.endLine = endLine;
  p.checkInfo.fileBase = "chip_top.v";
  p.checkInfo.topFile = true;
  return p;
}
}  // namespace

void BackendQtTest::previewCheckAndConcat() {
  QCOMPARE(portCheckLabel(checkPort("assign", 28, 28)),
           QStringLiteral("assign 구동 · 28행"));
  QCOMPARE(portCheckLabel(checkPort("ff", 120, 135)),
           QStringLiteral("FF 구동 · 120~135행"));
  vpe::PortInfo rd = checkPort("read", 140, 140);
  QCOMPARE(portCheckLabel(rd), QStringLiteral("로직 입력 · 140행"));
  vpe::PortInfo cmb = checkPort("comb", 12, 12);
  cmb.checkInfo.topFile = false;
  cmb.checkInfo.fileBase = "defs.vh";
  QCOMPARE(portCheckLabel(cmb), QStringLiteral("comb 구동 · defs.vh 12행"));
  vpe::PortInfo old = checkPort("assign", 0, 0);
  old.checkNote = "옛 점검 문구";
  QCOMPARE(portCheckLabel(old), QStringLiteral("옛 점검 문구"));
  vpe::PortInfo warn;
  warn.name = "y";
  warn.warning = "폭 미확정";
  QVERIFY(portHasIssue(warn));
  vpe::PortInfo concat;
  concat.name = "aa";
  concat.direction = "input";
  concat.widthKnown = true;
  concat.bitDepth = 1;
  concat.topType = "concat";
  vpe::TopConcatItem it;
  it.portBits = "[15:8]";
  it.netName = "bb";
  it.netBits = "[7:0]";
  it.bitSource = "선언";
  it.type = "wire";
  concat.concatItems.push_back(it);
  PreviewModel m;
  m.setPorts({rd, concat});
  QCOMPARE(m.data(m.index(0, 0), PreviewModel::CheckLabelRole).toString(),
           QStringLiteral("로직 입력 · 140행"));
  QCOMPARE(m.data(m.index(0, 0), PreviewModel::CheckLineRole).toInt(), 140);
  QCOMPARE(m.data(m.index(0, 0), PreviewModel::IssueRole).toBool(), true);
  const QVariantList items =
      m.data(m.index(1, 0), PreviewModel::ConcatItemsRole).toList();
  QCOMPARE(items.size(), 1);
  QCOMPARE(items[0].toMap().value("netName").toString(),
           QStringLiteral("bb"));
  QCOMPARE(items[0].toMap().value("bitSource").toString(),
           QStringLiteral("선언"));
}
