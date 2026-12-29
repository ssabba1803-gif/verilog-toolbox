#include <gtest/gtest.h>
#include <QMap>
#include <QString>
#include "verify/VerifyStub.h"
#include "verify_fixture.h"

TEST(VerifyStub, PortsOnlyWithParamsAndConcat) {
  const top::BuildResult b = vtest::baseFixture();
  ASSERT_TRUE(b.errors.isEmpty())
      << (b.errors.isEmpty() ? std::string()
                             : b.errors.first().toText().toStdString());
  const QMap<QString, QString> stubs =
      top::verify::buildVerifyStubs(b.modules, b.params);
  ASSERT_TRUE(stubs.contains("leaf"));
  const QString leaf = stubs.value("leaf");
  EXPECT_TRUE(leaf.contains("module leaf #(parameter WIDTH = 8) ("));
  EXPECT_TRUE(leaf.contains("  input wire [7:0] d,"));
  EXPECT_TRUE(leaf.contains("  input wire note_in,"));
  EXPECT_TRUE(leaf.contains("  input wire [WIDTH-1:0] pw\n"));
  EXPECT_TRUE(leaf.contains("endmodule"));
  EXPECT_FALSE(leaf.contains("assign"));
  EXPECT_EQ(leaf.count("module "), 1);
  ASSERT_TRUE(stubs.contains("src"));
  EXPECT_TRUE(stubs.value("src").contains("module src ("));
}

TEST(VerifyStub, ConcatPortDeclaredWithWidth) {
  const top::BuildResult b = vtest::concatFixture();
  ASSERT_TRUE(b.errors.isEmpty())
      << (b.errors.isEmpty() ? std::string()
                             : b.errors.first().toText().toStdString());
  const QMap<QString, QString> stubs =
      top::verify::buildVerifyStubs(b.modules, b.params);
  EXPECT_TRUE(stubs.value("clf").contains("  input wire [15:0] aa,"));
  EXPECT_TRUE(stubs.value("clo").contains("  output wire [15:0] zz\n"));
}

TEST(VerifyStub, DedupesModuleName) {
  top::ModuleSource m;
  m.moduleName = "fifo";
  m.instanceName = "u0";
  m.rows = {vtest::row(2, "input", "8", "a", "data", "input")};
  QVector<top::ModuleSource> mods{m, m};
  const QMap<QString, QString> stubs =
      top::verify::buildVerifyStubs(mods, {});
  EXPECT_EQ(stubs.size(), 1);
  EXPECT_TRUE(stubs.value("fifo").contains("input wire [7:0] a\n"));
}
