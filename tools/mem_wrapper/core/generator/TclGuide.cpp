#include "generator/TclInternal.h"

namespace mem {
namespace tgen {

QString controllerTcl(const Config& cfg) {
  const QString kind = cfg.memoryType;
  QStringList L;
  L << "# Vivado Tcl - Verilog Toolbox Memory Wrapper Generator";
  L << QString("# Module: %1   Memory: %2   %3 x %4 (Addr %5)")
             .arg(cfg.moduleName, kind).arg(cfg.depth)
             .arg(cfg.width).arg(cfg.addrWidth);
  L << "# blk_mem_gen cannot implement SDRAM/DRAM. Configure a controller IP:";
  if (kind == QLatin1String("SDRAM")) {
    L << "#   SDRAM: MIG 7 Series (Member of Memory Interface Generator) or";
    L << "#          an AXI memory controller + AXI interconnect.";
  } else {
    L << "#   DRAM : MIG DDR3/DDR4 (MIG 7 Series) or an AXI DDR controller.";
  }
  L << QString("# Steps:");
  L << QString("#   1. IP Catalog > Memory Interface Generator (MIG 7 Series)");
  L << QString("#      and pick the board's memory part and bus width %1.")
             .arg(cfg.width);
  L << QString("#   2. Native/AXI interface: address width %1, data width %2.")
             .arg(cfg.addrWidth).arg(cfg.width);
  L << "#   3. Generate the IP, then set IP Module Name in the Excel to the";
  L << QString("#      generated controller module name (now: %1).")
             .arg(cfg.ipModule);
  L << "#   4. Connect the wrapper role ports (clk, rst, en, we, addr, wdata,";
  L << "#      rdata, valid) to the controller's native or AXI ports.";
  L << QString("# Reference command (edit the .prj file first):");
  L << QString("#   create_ip -name mig_7series -vendor xilinx.com -library ip "
               "-module_name %1").arg(cfg.ipModule);
  L << QString("#   set_property -dict [list CONFIG.XML_INPUT_FILE "
               "{%1_mig.prj}] [get_ips %1]").arg(cfg.moduleName);
  L << QString("#   generate_target all [get_ips %1]").arg(cfg.ipModule);
  L << QString("puts \"%1: configure the MIG/AXI controller manually "
               "(see comments above).\"").arg(kind);
  return L.join(QLatin1Char('\n')) + QLatin1Char('\n');
}

}  // namespace tgen
}  // namespace mem
