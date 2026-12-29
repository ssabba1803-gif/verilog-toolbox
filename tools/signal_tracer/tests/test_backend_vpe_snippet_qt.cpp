#include <QtTest>
#include <QFile>
#include <QTemporaryDir>
#include <QString>
#include "backend/SourceSnippet.h"
#include "backend_qt_tests.h"

void BackendQtTest::snippetAroundCheckLine() {
  QTemporaryDir dir;
  QVERIFY(dir.isValid());
  const QString path = dir.filePath("top.v");
  QFile f(path);
  QVERIFY(f.open(QIODevice::WriteOnly));
  for (int i = 1; i <= 12; ++i) {
    f.write(QByteArray("line ") + QByteArray::number(i) + "\n");
  }
  f.close();
  vpe::PortInfo p;
  p.name = "en";
  p.direction = "input";
  p.checkNote = "점검해 보세요: assign L8";
  p.checkInfo.kind = "assign";
  p.checkInfo.line = 8;
  p.checkInfo.endLine = 9;
  p.checkInfo.fileBase = "chip_top.v";
  p.checkInfo.topFile = true;
  p.checkInfo.file = path.toStdString();
  const QVariantMap sn = buildCheckSnippet(p);
  QCOMPARE(sn.value("ok").toBool(), true);
  QCOMPARE(sn.value("start").toInt(), 4);
  QCOMPARE(sn.value("end").toInt(), 12);
  QCOMPARE(sn.value("firstHit").toInt(), 4);
  const QVariantList lines = sn.value("lines").toList();
  QCOMPARE(lines.size(), 9);
  QCOMPARE(lines[4].toMap().value("no").toInt(), 8);
  QCOMPARE(lines[4].toMap().value("hit").toBool(), true);
  QCOMPARE(lines[5].toMap().value("hit").toBool(), true);
  QCOMPARE(lines[0].toMap().value("no").toInt(), 4);
  QCOMPARE(sn.value("title").toString(),
           QStringLiteral("assign 구동 · 8~9행"));
  vpe::PortInfo bad;
  bad.name = "x";
  QCOMPARE(buildCheckSnippet(bad).value("ok").toBool(), false);
  vpe::PortInfo miss = p;
  miss.checkInfo.file = dir.filePath("missing.v").toStdString();
  QCOMPARE(buildCheckSnippet(miss).value("ok").toBool(), false);
}
