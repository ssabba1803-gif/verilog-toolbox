#include "generator/VerilogGen.h"
#include "generator/VerilogInternal.h"
#include "roles/RoleTable.h"

namespace mem {
namespace vgen {

QString rangeOf(int width) {
  if (width <= 1) { return QString(); }
  return QString("[%1:0] ").arg(width - 1);
}

QString headerBlock(const Config& cfg) {
  const QString rule = "// " + QString(64, QLatin1Char('-')) + "\n";
  QString out = rule;
  out += "// Verilog Toolbox - Memory Wrapper Generator (Verilog-2001)\n";
  out += QString("// Memory : %1  %2 x %3  (Addr Width %4)\n")
             .arg(cfg.memoryType).arg(cfg.depth).arg(cfg.width)
             .arg(cfg.addrWidth);
  out += QString("// Mode   : %1   IP module (FPGA_MEM): %2\n")
             .arg(cfg.mode, cfg.ipModule);
  out += "// Switch : define FPGA_MEM -> Xilinx IP instance\n";
  out += "//          otherwise      -> pure Verilog-2001 behavioral model\n";
  out += rule;
  return out;
}

QString declBlock(const QVector<MemPort>& ports) {
  QStringList lines;
  for (int i = 0; i < ports.size(); ++i) {
    const MemPort& p = ports.at(i);
    const QString dir = p.direction == QLatin1String("output")
        ? QStringLiteral("output") : QStringLiteral("input ");
    const QString comma = i + 1 < ports.size() ? "," : "";
    lines << QString("  %1 wire %2%3%4")
                 .arg(dir, rangeOf(p.width), p.signal, comma);
  }
  return lines.join(QLatin1Char('\n'));
}

QString fpgaBlock(const Config& cfg, const QVector<MemPort>& ports) {
  const bool ctrl = cfg.memoryType == QLatin1String("SDRAM") ||
                    cfg.memoryType == QLatin1String("DRAM");
  QString out = "  // Xilinx IP instance: " + cfg.ipModule +
                " (Role/IP Port mapping from Ports sheet)\n";
  if (ctrl) {
    out += "  // SDRAM/DRAM: Xilinx MIG/AXI controller interface "
           "(see the generated tcl guide)\n";
  } else {
    out += "  // Vivado: source create_" + cfg.moduleName +
           "_ip.tcl creates this IP configuration.\n";
  }
  out += "  " + cfg.ipModule + " u_ip (\n";
  QStringList conns;
  for (const RoleDef& rd : rolesFor(cfg.memoryType)) {
    const MemPort* p = portForRole(ports, QLatin1String(rd.name));
    const QString sig = p != nullptr ? p->signal : QStringLiteral("1'b1");
    conns << QString("    .%1 (%2)").arg(QLatin1String(rd.name), sig);
  }
  out += conns.join(QStringLiteral(",\n")) + "\n  );\n";
  return out;
}

QString sigOf(const QVector<MemPort>& ports, const QString& role) {
  const MemPort* p = portForRole(ports, role);
  return p != nullptr ? p->signal : QString();
}

QString regDecl(const QString& name, int width) {
  return QString("reg %1%2;").arg(rangeOf(width), name);
}

}  // namespace vgen

QString generateVerilog(const Config& cfg, const QVector<MemPort>& ports) {
  QString out = vgen::headerBlock(cfg);
  out += "module " + cfg.moduleName + " (\n";
  out += vgen::declBlock(ports);
  out += "\n);\n\n`ifdef FPGA_MEM\n";
  out += vgen::fpgaBlock(cfg, ports);
  out += "`else\n";
  out += vgen::behavBlock(cfg, ports);
  out += "`endif\n\nendmodule\n";
  return out;
}

}  // namespace mem
