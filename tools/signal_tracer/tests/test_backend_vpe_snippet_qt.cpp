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

namespace {
void setupCheck(vpe::PortInfo& p, const QString& path, int line,
                int endLine) {
  p.name = "en";
  p.direction = "input";
  p.checkInfo.kind = "assign";
  p.checkInfo.line = line;
  p.checkInfo.endLine = endLine;
  p.checkInfo.fileBase = "chip_top.v";
  p.checkInfo.topFile = true;
  p.checkInfo.file = path.toStdString();
}
}  // namespace

void BackendQtTest::snippetDecodesCp949Korean() {
  QTemporaryDir dir;
  QVERIFY(dir.isValid());
  const QString path = dir.filePath("cp949.v");
  QFile f(path);
  QVERIFY(f.open(QIODevice::WriteOnly));
  QByteArray raw = "// ";
  raw.append(static_cast<char>(0xC7));
  raw.append(static_cast<char>(0xD1));  // CP949 '한'
  raw.append("\nmodule top; endmodule\n");
  f.write(raw);
  f.close();
  vpe::PortInfo p;
  setupCheck(p, path, 1, 1);
  const QVariantMap sn = buildCheckSnippet(p);
  QCOMPARE(sn.value("ok").toBool(), true);
  const QVariantList lines = sn.value("lines").toList();
  QCOMPARE(lines.size(), 2);
  const QString first = lines[0].toMap().value("text").toString();
  QCOMPARE(first, QStringLiteral("// 한"));
  QVERIFY(!first.contains(QChar(0xFFFD)));
  QVERIFY(!first.contains('?'));
}

void BackendQtTest::snippetPartialReadEdgeCases() {
  QTemporaryDir dir;
  QVERIFY(dir.isValid());
  const QString path = dir.filePath("big.v");
  QFile f(path);
  QVERIFY(f.open(QIODevice::WriteOnly));
  for (int i = 1; i <= 40000; ++i) {
    f.write(QByteArray("wire w") + QByteArray::number(i) + "\r\n");
  }
  f.write("last line no newline");
  f.close();
  vpe::PortInfo head;
  setupCheck(head, path, 2, 3);
  const QVariantMap h = buildCheckSnippet(head);
  QCOMPARE(h.value("ok").toBool(), true);
  QCOMPARE(h.value("start").toInt(), 1);
  QCOMPARE(h.value("end").toInt(), 7);
  const QVariantList hl = h.value("lines").toList();
  QCOMPARE(hl.size(), 7);
  QCOMPARE(hl[1].toMap().value("text").toString(), QString("wire w2"));
  QCOMPARE(hl[1].toMap().value("no").toInt(), 2);
  QCOMPARE(hl[1].toMap().value("hit").toBool(), true);
  vpe::PortInfo tail;
  setupCheck(tail, path, 40001, 40001);
  const QVariantMap t = buildCheckSnippet(tail);
  QCOMPARE(t.value("ok").toBool(), true);
  QCOMPARE(t.value("end").toInt(), 40001);
  const QVariantList tl = t.value("lines").toList();
  QCOMPARE(tl.last().toMap().value("text").toString(),
           QString("last line no newline"));
}
