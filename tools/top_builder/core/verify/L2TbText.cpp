#include "verify/L2Internal.h"

namespace top::verify::l2detail {

QString renderTb(const Model& m, const QMap<QString, QString>& stubs) {
  QStringList out;
  out << "// Top Builder L2 black-box stub connection check testbench";
  out << QString("// Top: %1 · TB: %2").arg(m.topName, m.tbModule);
  out << "`timescale 1ns/1ps";
  for (auto it = stubs.constBegin(); it != stubs.constEnd(); ++it) {
    out << "" << it.value().trimmed();
  }
  out << "" << QString("module %1;").arg(m.tbModule);
  out << tbDeclText(m);
  out << tbTaskText();
  out << "  initial begin";
  out << tbStepText(m);
  out << "  end";
  out << "endmodule";
  return out.join("\n") + "\n";
}

}  // namespace top::verify::l2detail
