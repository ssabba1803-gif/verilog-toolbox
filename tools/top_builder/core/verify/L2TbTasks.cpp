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

// 싱크 벡터를 기대 벡터와 한 번에 비교하고, 틀린 비트의 라벨만 출력한다.
QString vecTaskText(const Model& m, const QVector<int>& netIdx) {
  const int n = netIdx.size();
  QStringList refs;
  for (int j = n - 1; j >= 0; --j) {
    refs << m.sinks.at(netIdx.at(j)).ref;
  }
  const QString joined = refs.join(", ");
  const QString rhs = n == 1 ? joined : "{" + joined + "}";
  QStringList out;
  out << "  task sample_vec;";
  out << "    begin";
  out << "      l2_vec = " + rhs + ";";
  out << "    end";
  out << "  endtask";
  out << "  task chk_vec;";
  out << QString("    input [%1:0] exp;").arg(n - 1);
  out << "    integer i;";
  out << "    begin";
  out << "      if (l2_vec === exp) begin";
  out << "        net_pass = net_pass + 1; l2_pass = l2_pass + 1;";
  out << "      end else begin";
  out << QString("        for (i = 0; i < %1; i = i + 1) begin").arg(n);
  out << "          if (l2_vec[i] !== exp[i]) begin";
  out << "            net_fail = net_fail + 1; l2_fail = l2_fail + 1;";
  out << "            $display(\"L2_FAIL NET %0s exp=%b got=%b\", "
         "net_label(i), exp[i], l2_vec[i]);";
  out << "          end";
  out << "        end";
  out << "      end";
  out << "    end";
  out << "  endtask";
  out << "  function [8*64-1:0] net_label;";
  out << "    input integer idx;";
  out << "    begin";
  out << "      case (idx)";
  for (int j = 0; j < n; ++j) {
    out << QString("        %1: net_label = \"%2\";")
               .arg(j).arg(m.sinks.at(netIdx.at(j)).label);
  }
  out << "        default: net_label = \"?\";";
  out << "      endcase";
  out << "    end";
  out << "  endfunction";
  return out.join("\n");
}

QString vecDeclText(const Model& m) {
  const int n = netSinkOrder(m).size();
  if (n == 0) { return QString(); }
  return QString("  reg [%1:0] l2_vec;").arg(n - 1);
}

}  // namespace

QString tbDeclText(const Model& m) {
  QStringList out;
  for (const TopPort& p : m.topPorts) { out << portDecl(p); }
  const QString vecDecl = vecDeclText(m);
  if (!vecDecl.isEmpty()) { out << vecDecl; }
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

QString tbTaskText(const Model& m) {
  QStringList out;
  out << taskText("chk_const", "CONST", "const_pass", "const_fail");
  const QVector<int> netIdx = netSinkOrder(m);
  if (netIdx.isEmpty()) { return out.join("\n"); }
  out << vecTaskText(m, netIdx);
  return out.join("\n");
}

}  // namespace top::verify::l2detail
