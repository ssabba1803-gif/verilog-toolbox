#include "verify/L2Internal.h"

namespace top::verify::l2detail {
namespace {

QString rangeText(int width) {
  if (width <= 1) { return QString(); }
  return QString(" [%1:0]").arg(width - 1);
}

QString portDecl(const TopPort& p) {
  const QString kind = p.dir == QLatin1String("input")
                           ? QStringLiteral("reg") : QStringLiteral("wire");
  return QString("  %1%2 %3;").arg(kind, rangeText(p.width), p.name);
}

QString taskText(const QString& name, const QString& cls,
                 const QString& passVar, const QString& failVar) {
  QStringList out;
  out << QString("  task %1;").arg(name);
  out << "    input got;";
  out << "    input exp;";
  out << "    input [8*64-1:0] label;";
  out << "    begin";
  out << "      if (got === exp) begin";
  out << QString("        %1 = %1 + 1;").arg(passVar);
  out << "        l2_pass = l2_pass + 1;";
  out << "      end else begin";
  out << QString("        %1 = %1 + 1;").arg(failVar);
  out << "        l2_fail = l2_fail + 1;";
  out << "        $display(\"L2_FAIL " + cls +
         " %0s exp=%b got=%b\", label, exp, got);";
  out << "      end";
  out << "    end";
  out << "  endtask";
  return out.join("\n");
}

}  // namespace

QString tbDeclText(const Model& m) {
  QStringList out;
  for (const TopPort& p : m.topPorts) { out << portDecl(p); }
  out << "  integer l2_pass;";
  out << "  integer l2_fail;";
  out << "  integer const_pass;";
  out << "  integer const_fail;";
  out << "  integer net_pass;";
  out << "  integer net_fail;";
  if (m.topPorts.isEmpty()) {
    out << QString("  %1 dut ();").arg(m.topName);
    return out.join("\n");
  }
  out << QString("  %1 dut (").arg(m.topName);
  for (int i = 0; i < m.topPorts.size(); ++i) {
    const TopPort& p = m.topPorts.at(i);
    const QString comma = (i + 1 < m.topPorts.size()) ? "," : "";
    out << QString("    .%1 (%1)%2").arg(p.name, comma);
  }
  out << "  );";
  return out.join("\n");
}

QString tbTaskText() {
  QStringList out;
  out << taskText("chk_const", "CONST", "const_pass", "const_fail");
  out << taskText("chk_net", "NET", "net_pass", "net_fail");
  return out.join("\n");
}

}  // namespace top::verify::l2detail
