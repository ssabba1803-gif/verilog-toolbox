#include <gtest/gtest.h>
#include <QSettings>
#include <QStringList>
#include <QTemporaryDir>
#include <QVariant>
#include "../../../shell/ToolRegistry.h"
#include "../../../shell/ToolSetup.h"

namespace {
QStringList ids(const ToolRegistry& reg) {
  QStringList out;
  for (const QVariant& v : reg.tools()) {
    out << v.toMap().value("id").toString();
  }
  return out;
}
}  // namespace

TEST(SidebarOrder, DefaultToolOrderTitles) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  QSettings store(tmp.filePath("settings.ini"), QSettings::IniFormat);
  ToolRegistry reg(&store);
  registerAllTools(reg);
  EXPECT_EQ(ids(reg), (QStringList{"port_extractor", "top_builder",
                                   "tb_generator", "apb_reg_generator",
                                   "apb_demux_gen", "mem_wrapper",
                                   "hierarchy_extractor", "signal_tracer"}));
  QStringList titles;
  for (const QVariant& v : reg.tools()) {
    titles << v.toMap().value("title").toString();
  }
  EXPECT_EQ(titles, (QStringList{"Port Ext", "Top Gen", "TB Gen",
                                 "APB Reg Gen", "APB Demux Gen",
                                 "Mem Wrap Gen", "Hier Tree",
                                 "Signal Tracer"}));
}
