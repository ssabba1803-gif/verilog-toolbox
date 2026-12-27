#include "generator/TclGen.h"
#include "generator/TclInternal.h"
#include "roles/RoleTable.h"

namespace mem {
namespace tgen {

QStringList blockRamProps(const Config& cfg,
                          const QVector<MemPort>& ports) {
  const bool hasEnA = portForRole(ports, "ena") != nullptr;
  const bool hasEnB = portForRole(ports, "enb") != nullptr;
  const QString enA = hasEnA ? "Use_ENA_Pin" : "Always_Enabled";
  const QString enB = hasEnB ? "Use_ENB_Pin" : "Always_Enabled";
  const QString w = QString::number(cfg.width);
  const QString d = QString::number(cfg.depth);
  QStringList p;
  if (cfg.memoryType == QLatin1String("ROM")) {
    p << "CONFIG.Memory_Type {ROM}"
      << QString("CONFIG.Write_Width_A {%1}").arg(w)
      << QString("CONFIG.Write_Depth_A {%1}").arg(d)
      << QString("CONFIG.Read_Width_A {%1}").arg(w)
      << QString("CONFIG.Enable_A {%1}").arg(enA)
      << "CONFIG.Load_Init_File {true}"
      << QString("CONFIG.Coe_File {%1}").arg(cfg.moduleName + ".coe");
    return p;
  }
  if (cfg.memoryType == QLatin1String("SRAM_2P")) {
    p << "CONFIG.Memory_Type {Simple_Dual_Port_RAM}"
      << QString("CONFIG.Write_Width_A {%1}").arg(w)
      << QString("CONFIG.Write_Depth_A {%1}").arg(d)
      << QString("CONFIG.Read_Width_B {%1}").arg(w)
      << QString("CONFIG.Read_Depth_B {%1}").arg(d)
      << QString("CONFIG.Enable_A {%1}").arg(enA)
      << QString("CONFIG.Enable_B {%1}").arg(enB);
    return p;
  }
  p << "CONFIG.Memory_Type {Single_Port_RAM}"
    << QString("CONFIG.Write_Width_A {%1}").arg(w)
    << QString("CONFIG.Write_Depth_A {%1}").arg(d)
    << QString("CONFIG.Read_Width_A {%1}").arg(w)
    << QString("CONFIG.Operating_Mode_A {%1}").arg(cfg.mode)
    << QString("CONFIG.Enable_A {%1}").arg(enA);
  return p;
}

}  // namespace tgen

QString generateTcl(const Config& cfg, const QVector<MemPort>& ports) {
  if (cfg.memoryType == QLatin1String("SDRAM") ||
      cfg.memoryType == QLatin1String("DRAM")) {
    return tgen::controllerTcl(cfg);
  }
  const QString scriptName = "create_" + cfg.moduleName + "_ip.tcl";
  QStringList L;
  L << "# Vivado Tcl - Verilog Toolbox Memory Wrapper Generator";
  L << QString("# Module: %1   Memory: %2   %3 x %4 (Addr %5)")
             .arg(cfg.moduleName, cfg.memoryType).arg(cfg.depth)
             .arg(cfg.width).arg(cfg.addrWidth);
  L << "# Usage: in Vivado Tcl Console run:  source " + scriptName;
  if (cfg.memoryType == QLatin1String("ROM")) {
    L << "# Place " + cfg.moduleName + ".coe next to this script "
         "(or update Coe_File to its full path).";
  }
  L << QString("create_ip -name blk_mem_gen -vendor xilinx.com "
               "-library ip -module_name %1").arg(cfg.ipModule);
  L << "set_property -dict [list \\";
  for (const QString& prop : tgen::blockRamProps(cfg, ports)) {
    L << "  " + prop + " \\";
  }
  L << QString("] [get_ips %1]").arg(cfg.ipModule);
  L << QString("generate_target all [get_ips %1]").arg(cfg.ipModule);
  return L.join(QLatin1Char('\n')) + QLatin1Char('\n');
}

}  // namespace mem
