#include <gtest/gtest.h>
#include <QFile>
#include <QTemporaryDir>
#include "api/MemBuilder.h"
#include "lint_dump_util.h"
#include "mem_designs.h"
#include "roles/RoleTable.h"

namespace {

QString stubText(const mem::Config& cfg) {
  QStringList lines;
  lines << QString("module %1 (").arg(cfg.ipModule);
  const QVector<mem::RoleDef>& roles = mem::rolesFor(cfg.memoryType);
  for (int i = 0; i < roles.size(); ++i) {
    const mem::RoleDef& rd = roles.at(i);
    const int w = mem::expectedWidth(rd, cfg.addrWidth, cfg.width);
    const QString rng = w > 1 ? QString("[%1:0] ").arg(w - 1) : QString();
    const QString dir = QLatin1String(rd.dir) == QLatin1String("output")
        ? QStringLiteral("output") : QStringLiteral("input ");
    const QString comma = i + 1 < roles.size() ? "," : "";
    lines << QString("  %1 wire %2%3%4")
                 .arg(dir, rng, QLatin1String(rd.name), comma);
  }
  lines << ");" << "endmodule" << "";
  return lines.join(QLatin1Char('\n'));
}

bool dumpOne(const QString& name, const mem::Design& design) {
  mem::MemResult r;
  if (!mem::buildFromDesign(design, r)) { return false; }
  const bool ok1 = memtest::dumpMem("mem", name + ".v", r.verilog);
  const QString fpga = "`define FPGA_MEM\n" + r.verilog + "\n" +
                       stubText(r.cfg);
  const bool ok2 = memtest::dumpMem("mem_fpga", name + ".v", fpga);
  return ok1 && ok2;
}

}  // namespace

TEST(LintDump, MemSram1p) {
  EXPECT_TRUE(dumpOne("sram_1p_example", memtest::sram1p()));
}

TEST(LintDump, MemSram2p) {
  EXPECT_TRUE(dumpOne("sram_2p_example", memtest::sram2p()));
}

TEST(LintDump, MemRom) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString hexPath = dir.filePath("rom_init.hex");
  QFile f(hexPath);
  ASSERT_TRUE(f.open(QIODevice::WriteOnly));
  QStringList lines;
  for (int i = 0; i < 16; ++i) { lines << "00"; }
  f.write((lines.join('\n') + '\n').toUtf8());
  f.close();
  EXPECT_TRUE(dumpOne("rom_example", memtest::rom(hexPath)));
}

TEST(LintDump, MemSdram) {
  EXPECT_TRUE(dumpOne("sdram_wrapper", memtest::controller("SDRAM")));
}

TEST(LintDump, MemDram) {
  EXPECT_TRUE(dumpOne("dram_wrapper", memtest::controller("DRAM")));
}
