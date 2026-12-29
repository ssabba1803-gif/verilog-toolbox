#include <gtest/gtest.h>
#include <QString>
#include <QStringList>
#include "../../../shell/ShellArgs.h"

namespace {

using toolbox_shell::normalizeToolId;
using toolbox_shell::parsePopupArgs;
using toolbox_shell::PopupRequest;

QStringList args(std::initializer_list<const char*> list) {
  QStringList out;
  for (const char* s : list) { out << QString::fromLatin1(s); }
  return out;
}

}  // namespace

TEST(ShellPopupArgs, ParsesPopupToolAndPath) {
  PopupRequest req;
  QString err;
  EXPECT_TRUE(parsePopupArgs(
      args({"verilog_toolbox", "--popup", "port_extractor", "/tmp/a.v"}),
      req, err)) << err.toStdString();
  EXPECT_TRUE(req.popup);
  EXPECT_EQ(req.toolId, QString("port_extractor"));
  EXPECT_EQ(req.path, QString("/tmp/a.v"));
  EXPECT_TRUE(err.isEmpty());
}

TEST(ShellPopupArgs, AliasesNormalizeToCanonicalId) {
  EXPECT_EQ(normalizeToolId("port_ext"), QString("port_extractor"));
  EXPECT_EQ(normalizeToolId("Port Ext"), QString("port_extractor"));
  EXPECT_EQ(normalizeToolId("top_gen"), QString("top_builder"));
  EXPECT_EQ(normalizeToolId("Top-Gen"), QString("top_builder"));
  EXPECT_EQ(normalizeToolId("tb_gen"), QString("tb_generator"));
  EXPECT_EQ(normalizeToolId("apb_reg"), QString("apb_reg_generator"));
  EXPECT_EQ(normalizeToolId("apb_demux"), QString("apb_demux_gen"));
  EXPECT_EQ(normalizeToolId("mem_wrap"), QString("mem_wrapper"));
  EXPECT_EQ(normalizeToolId("hier_tree"), QString("hierarchy_extractor"));
  EXPECT_EQ(normalizeToolId("signal_trace"), QString("signal_tracer"));
  EXPECT_EQ(normalizeToolId("nope"), QString());
}

TEST(ShellPopupArgs, MissingArgumentsAndUnknownToolReportError) {
  PopupRequest req;
  QString err;
  EXPECT_FALSE(parsePopupArgs(args({"verilog_toolbox", "--popup", "top_gen"}),
                              req, err));
  EXPECT_FALSE(err.isEmpty());
  EXPECT_FALSE(req.popup);
  err.clear();
  EXPECT_FALSE(parsePopupArgs(
      args({"verilog_toolbox", "--popup", "ghost", "/tmp/a.v"}), req, err));
  EXPECT_FALSE(err.isEmpty());
  EXPECT_NE(err.indexOf("ghost"), -1);
  err.clear();
  EXPECT_FALSE(parsePopupArgs(
      args({"verilog_toolbox", "--popup", "top_gen", "   "}), req, err));
  EXPECT_FALSE(err.isEmpty());
}

TEST(ShellPopupArgs, NoPopupFlagIsNotPopup) {
  PopupRequest req;
  QString err;
  EXPECT_FALSE(parsePopupArgs(args({"verilog_toolbox"}), req, err));
  EXPECT_TRUE(err.isEmpty());
  EXPECT_FALSE(req.popup);
  EXPECT_TRUE(parsePopupArgs(
      args({"verilog_toolbox", "--help"}), req, err) == false);
  EXPECT_TRUE(err.isEmpty());
}
