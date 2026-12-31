#include <QtTest>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <QUrl>
#include "backend/SettingsStore.h"
#include "backend/VpeFolderController.h"
#include "backend_qt_tests.h"

namespace {
bool writeText(const QString& path, const QByteArray& text) {
  QFile f(path);
  return f.open(QIODevice::WriteOnly) && f.write(text) == text.size();
}
}  // namespace

// 폴더를 드롭하면 출력 경로가 그 폴더로 자동 변경되고,
// 사용자가 직접 바꾼 경로는 새 폴더를 열기 전까지 유지된다.
void BackendQtTest::vpeFolderOutputDir() {
  QTemporaryDir tmp;
  QVERIFY(tmp.isValid());
  QDir d(tmp.path());
  const QString dropA = d.filePath("rtl_a");
  const QString dropB = d.filePath("rtl_b");
  const QString lastOut = d.filePath("last_out");
  QVERIFY(d.mkpath(dropA));
  QVERIFY(d.mkpath(dropB));
  QVERIFY(d.mkpath(lastOut));
  QVERIFY(writeText(dropA + "/top.v",
                    "module top (input clk);\nendmodule\n"));
  QVERIFY(writeText(dropB + "/sub.v",
                    "module sub (input a);\nendmodule\n"));
  SettingsStore settings(d.filePath("settings.ini"));
  settings.setOutputDir(lastOut);  // 이전 저장 폴더가 남아 있어도
  VpeFolderController fc(&settings);
  fc.openFolder(dropA);
  QCOMPARE(fc.ui().value("folder").toString(), dropA);
  QVERIFY(fc.ui().value("recognizedCount").toInt() >= 1);
  QCOMPARE(fc.ui().value("outputDir").toString(), dropA);
  fc.openFolder(QUrl::fromLocalFile(dropB).toString());
  QCOMPARE(fc.ui().value("outputDir").toString(), dropB);
  // 사용자가 직접 바꾸면 그 경로로 저장한다.
  fc.setOutputDir(lastOut);
  QCOMPARE(fc.ui().value("outputDir").toString(), lastOut);
  // 없는 경로는 무시하고 이전 값을 지킨다.
  fc.setOutputDir(d.filePath("no_such_dir"));
  QCOMPARE(fc.ui().value("outputDir").toString(), lastOut);
  // 새로고침은 수동으로 정한 출력 폴더를 유지한다.
  fc.reloadFolder();
  QCOMPARE(fc.ui().value("outputDir").toString(), lastOut);
  // 다른 폴더를 새로 열면 그 폴더 경로로 다시 자동 변경된다.
  fc.openFolder(dropA);
  QCOMPARE(fc.ui().value("outputDir").toString(), dropA);
}
