#include "generator/ConstraintInternal.h"
#include "validator/ClockResetLint.h"

namespace top {
namespace cdetail {

PortLists splitPorts(const QVector<NetInfo>& nets) {
  PortLists p;
  for (const NetInfo& net : nets) {
    if (net.topType == "input" && isClockName(net.name)) {
      p.clocks << net.name;
      continue;
    }
    if (net.topType == "input" && isResetName(net.name)) {
      p.resets << net.name;
      continue;
    }
    if (net.topType == "input") { p.inputs << net.name; }
    if (net.topType == "output") { p.outputs << net.name; }
  }
  return p;
}

void addClocks(const PortLists& p, QStringList& out) {
  out << "# ---- 1) Clocks: replace <TODO: ...> with real values ----";
  if (p.clocks.isEmpty()) {
    out << "# (no clock-name input port found; add create_clock yourself)";
  }
  for (const QString& name : p.clocks) {
    out << QString("# create_clock -name <TODO: clock_name> "
                   "-period <TODO: period_ns> [get_ports {%1}]").arg(name);
  }
  out << "# set_clock_uncertainty <TODO: uncertainty_ns> "
         "[get_clocks <TODO: clock_name>]";
  out << "# set_clock_transition <TODO: transition_ns> "
         "[get_clocks <TODO: clock_name>]";
  out << "";
}

void addResetAndIo(const PortLists& p, QStringList& out) {
  out << "# ---- 2) Reset false paths ----";
  if (p.resets.isEmpty()) { out << "# (no reset-name input port found)"; }
  for (const QString& name : p.resets) {
    out << QString("# set_false_path -from [get_ports {%1}]").arg(name);
  }
  out << "";
  out << "# ---- 3) Input delays (non-clock, non-reset inputs) ----";
  for (const QString& name : p.inputs) {
    out << QString("# set_input_delay -clock <TODO: clock_name> "
                   "-max <TODO: input_delay_ns> [get_ports {%1}]").arg(name);
    out << QString("# set_input_delay -clock <TODO: clock_name> "
                   "-min <TODO: input_delay_ns> [get_ports {%1}]").arg(name);
  }
  out << "";
  out << "# ---- 4) Output delays ----";
  for (const QString& name : p.outputs) {
    out << QString("# set_output_delay -clock <TODO: clock_name> "
                   "-max <TODO: output_delay_ns> [get_ports {%1}]").arg(name);
    out << QString("# set_output_delay -clock <TODO: clock_name> "
                   "-min <TODO: output_delay_ns> [get_ports {%1}]").arg(name);
  }
  out << "";
}

}  // namespace cdetail
}  // namespace top
