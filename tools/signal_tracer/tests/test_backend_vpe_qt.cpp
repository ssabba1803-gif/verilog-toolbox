#include <QtTest>
#include <QString>
#include "backend/PreviewModel.h"
#include "backend/VpeAppController.h"
#include "backend_qt_tests.h"

void BackendQtTest::vpeControllerState() {
  VpeAppController c;
  QCOMPARE(c.ui().value("screen").toString(), QStringLiteral("drop"));
  QCOMPARE(c.ui().value("autoReload").toBool(), true);
  c.setAutoReload(false);
  QCOMPARE(c.ui().value("autoReload").toBool(), false);
  QVERIFY(c.ui().value("statusText").toString().contains(
      QStringLiteral("자동 다시 읽기")));
  QVERIFY(!c.steps().isEmpty());
  QCOMPARE(c.ui().value("inputName").toString(), QString());
  QCOMPARE(c.ui().value("topPath").toString(), QString());
  QVERIFY(!c.ui().contains("topStatus"));
  c.reset();
  QCOMPARE(c.ui().value("hasInput").toBool(), false);
}

void BackendQtTest::previewModelSearch() {
  PreviewModel m;
  vpe::PortInfo a;
  a.name = "cfg_a";
  a.direction = "input";
  vpe::PortInfo b;
  b.name = "stat_b";
  b.direction = "output";
  m.setPorts({a, b});
  QCOMPARE(m.rowCount(), 2);
  m.setSearch("cfg");
  QCOMPARE(m.rowCount(), 1);
  QCOMPARE(m.sourceRow(0), 0);
  m.setSearch("");
  QCOMPARE(m.rowCount(), 2);
}

QTEST_GUILESS_MAIN(BackendQtTest)
