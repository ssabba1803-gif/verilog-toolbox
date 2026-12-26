#include "generator/ConstraintDraft.h"
#include <QStringList>
#include "generator/ConstraintInternal.h"

namespace top {
namespace {

using cdetail::PortLists;

void addXdc(const PortLists& p, QStringList& out) {
  out << "# ---- 5) XDC extras (Vivado): real package pins / IO standard ----";
  const QStringList all = p.clocks + p.resets + p.inputs + p.outputs;
  for (const QString& name : all) {
    out << QString("# set_property PACKAGE_PIN <TODO: pin> "
                   "[get_ports {%1}]").arg(name);
    out << QString("# set_property IOSTANDARD <TODO: LVCMOS33> "
                   "[get_ports {%1}]").arg(name);
  }
  out << "";
}

}  // namespace

QString buildConstraintDraft(const QString& topName,
                             const QVector<NetInfo>& nets, bool xdc) {
  const PortLists ports = cdetail::splitPorts(nets);
  QStringList out;
  out << "# ------------------------------------------------------------"
         "------";
  out << "# Top Builder constraint draft (SDC / XDC common Tcl subset)";
  out << QString("# Top module: %1").arg(topName);
  out << "# AUTO-GENERATED DRAFT. Every number is a <TODO: ...> placeholder";
  out << "# on purpose; fill in real values from your timing spec first,";
  out << "# then uncomment the lines you need.";
  out << "# ------------------------------------------------------------"
         "------";
  out << "";
  cdetail::addClocks(ports, out);
  cdetail::addResetAndIo(ports, out);
  if (xdc) { addXdc(ports, out); }
  out << "# Note: this draft only knows port names and directions.";
  out << "# Verify all constraints with your own STA/lint tool.";
  return out.join("\n") + "\n";
}

}  // namespace top
