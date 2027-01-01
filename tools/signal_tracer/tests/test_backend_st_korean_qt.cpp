#include <QtTest>
#include <stdlib.h>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>
#include "backend/HierAppController.h"
#include "backend/StAppController.h"
#include "backend_qt_tests.h"

namespace {

// 최소 합성 결과: top -> u0 한 단계와 clk/dout, 소스 top.sv.
hv::HierarchyResult miniResult(const QString& rootDir) {
  hv::HierarchyResult r;
  r.ok = true;
  r.selectedTop = "top";
  r.rootDir = rootDir.toStdString();
  r.sourceFiles = {"top.sv"};
  r.connectReady = true;
  r.connect.topName = "top";
  r.maxDepth = 2;
  r.nodes.resize(2);
  r.nodes[0].fullPath = "top";
  r.nodes[0].moduleName = "top";
  r.nodes[0].childCount = 1;
  r.nodes[1].depth = 1;
  r.nodes[1].parent = "top";
  r.nodes[1].fullPath = "top.u0";
  r.nodes[1].instanceName = "u0";
  r.nodes[1].moduleName = "sub";
  r.connect.nets.push_back({"clk", 1, "wire", "top.sv", 1});
  r.connect.nets.push_back({"dout", 1, "wire", "top.sv", 2});
  return r;
}

// Windows에서는 _wputenv_s로 유니코드 환경 변수를 써야 한글 경로가 그대로
// 전달된다(_putenv_s는 ANSI 코드페이지로 해석해 깨진다).
void setEnvPath(const char* name, const QString& value) {
#ifdef Q_OS_WIN
  _wputenv_s(QString::fromLatin1(name).toStdWString().c_str(),
             value.toStdWString().c_str());
#else
  qputenv(name, value.toUtf8());
#endif
}

void restoreEnvPath(const char* name, const QString& old) {
#ifdef Q_OS_WIN
  _wputenv_s(QString::fromLatin1(name).toStdWString().c_str(),
             old.toStdWString().c_str());
#else
  if (old.isNull()) {
    qunsetenv(name);
    return;
  }
  qputenv(name, old.toUtf8());
#endif
}

}  // namespace

// 한글 %TEMP%·한글 저장 경로에서도 Signal Tracer PPTX 저장이 끝까지 돼야 한다.
void BackendQtTest::signalTracerPptxKoreanTempPath() {
  QTemporaryDir tmp;
  QVERIFY(tmp.isValid());
  QFile f(tmp.filePath("top.sv"));
  QVERIFY(f.open(QIODevice::WriteOnly));
  f.write("module top(input wire clk, output wire dout);\n"
          "  assign dout = clk;\nendmodule\n");
  f.close();
  HierAppController hier;
  hier.adoptSharedResult(miniResult(tmp.path()), hv::ScanConfig{});
  StAppController st(&hier);
  st.useHierarchyCache();
  st.trace("dout");
  QVERIFY(st.ui().value("hasTrace").toBool());
  const QString kdir = tmp.filePath(QString::fromUtf8("한글_임시"));
  QVERIFY(QDir().mkpath(kdir));
  const QString oldTmpDir = qEnvironmentVariable("TMPDIR");
  const QString oldTmp = qEnvironmentVariable("TMP");
  const QString oldTemp = qEnvironmentVariable("TEMP");
  setEnvPath("TMPDIR", kdir);
  setEnvPath("TMP", kdir);
  setEnvPath("TEMP", kdir);
#ifndef Q_OS_WIN
  QCOMPARE(QDir::cleanPath(QDir::tempPath()), QDir::cleanPath(kdir));
#endif
  const QString out = tmp.filePath(QString::fromUtf8("신호 연결도.pptx"));
  st.savePptx(out);
  restoreEnvPath("TMPDIR", oldTmpDir);
  restoreEnvPath("TMP", oldTmp);
  restoreEnvPath("TEMP", oldTemp);
  const QString err = st.ui().value("errorText").toString();
  QVERIFY2(err.isEmpty(), qPrintable(err));
  QVERIFY(QFileInfo::exists(out));
  QVERIFY(QDir(kdir)
              .entryList({QStringLiteral("vt_st_*.pptx")}, QDir::Files)
              .isEmpty());
}
