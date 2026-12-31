#include <QtTest>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStringList>
#include <QTemporaryDir>
#include "backend/HierAppController.h"
#include "backend/StAppController.h"
#include "backend_qt_tests.h"

#ifndef Q_OS_WIN
#include <csignal>
#include <sys/resource.h>
#endif

namespace {

// 최소 합성 결과: top -> u0 한 단계와 넷 clk/dout, 소스 top.sv.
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

int countPptxTemps() {
  return QDir(QDir::tempPath())
      .entryList({QStringLiteral("vt_st_*.pptx")}, QDir::Files).size();
}

}  // namespace

void BackendQtTest::signalTracerPptxTempCleanup() {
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
  const int before = countPptxTemps();
  const QString out = tmp.filePath("out.pptx");
  st.savePptx(out);
  QVERIFY2(st.ui().value("errorText").toString().isEmpty(),
           qPrintable(st.ui().value("errorText").toString()));
  QVERIFY(QFileInfo::exists(out));
  QCOMPARE(countPptxTemps(), before);
#ifndef Q_OS_WIN
  // 임시 파일을 만든 뒤 쓰기가 실패하는 상황(파일 크기 제한)에서도
  // vt_st_*.pptx 임시 파일이 남지 않아야 한다.
  QTemporaryDir tmp2;
  QVERIFY(tmp2.isValid());
  const QByteArray oldTmpDir = qgetenv("TMPDIR");
  qputenv("TMPDIR", tmp2.path().toUtf8());
  struct rlimit oldLim;
  QCOMPARE(getrlimit(RLIMIT_FSIZE, &oldLim), 0);
  struct rlimit lim = oldLim;
  lim.rlim_cur = 64;
  auto oldHandler = std::signal(SIGXFSZ, SIG_IGN);
  QCOMPARE(setrlimit(RLIMIT_FSIZE, &lim), 0);
  st.savePptx(tmp.filePath("fail.pptx"));
  setrlimit(RLIMIT_FSIZE, &oldLim);
  std::signal(SIGXFSZ, oldHandler);
  if (oldTmpDir.isEmpty()) {
    qunsetenv("TMPDIR");
  } else {
    qputenv("TMPDIR", oldTmpDir);
  }
  const QString err = st.ui().value("errorText").toString();
  QVERIFY(err.contains(QStringLiteral("원인")));
  QVERIFY(!QFileInfo::exists(tmp.filePath("fail.pptx")));
  QVERIFY(QDir(tmp2.path())
              .entryList({QStringLiteral("vt_st_*.pptx")}, QDir::Files)
              .isEmpty());
#endif
}
