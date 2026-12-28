#include <QtTest>
#include <QFile>
#include <QStringList>
#include <QTemporaryDir>
#include "backend/HierAppController.h"
#include "backend/StAppController.h"
#include "backend_qt_tests.h"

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

}  // namespace

void BackendQtTest::hierDepthState() {
  HierAppController h;
  h.adoptSharedResult(miniResult(QString()), hv::ScanConfig{});
  QCOMPARE(h.ui().value("hasResult").toBool(), true);
  QCOMPARE(h.ui().value("maxDepth").toInt(), 2);
  QVERIFY(h.ui().value("depthOptions").toStringList().contains("2"));
  h.setDisplayDepth(1);
  QCOMPARE(h.ui().value("depthValue").toInt(), 1);
  h.setDisplayDepth(0);
  QCOMPARE(h.ui().value("depthValue").toInt(), -1);
  h.setTreeSearch("u0");
  QCOMPARE(h.ui().value("searchText").toString(), QStringLiteral("u0"));
  h.toggleTreeNode("top");
  QVERIFY(h.ui().value("treeShown").toInt() >= 0);
  QVERIFY(h.ui().value("cacheSerial").toInt() >= 1);
}

void BackendQtTest::signalTracerCodePicker() {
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
  QCOMPARE(st.ui().value("hasGraph").toBool(), true);
  QCOMPARE(st.codeFiles(), QStringList{QStringLiteral("top.sv")});
  st.setQuery("do");
  QCOMPARE(st.ui().value("query").toString(), QStringLiteral("do"));
  QCOMPARE(st.ui().value("suggestions").toStringList(),
           QStringList{QStringLiteral("dout")});
  QVERIFY(st.codeView().isEmpty());
  st.pickCodeFile(0);
  QCOMPARE(st.codeView().value("relPath").toString(),
           QStringLiteral("top.sv"));
  QVERIFY(st.codeView().value("totalLines").toInt() >= 3);
  QVERIFY(!st.codeView().value("lines").toList().isEmpty());
}
