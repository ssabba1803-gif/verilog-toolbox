#include "sim/TbInternal.h"

namespace apb_demux {
namespace tbd {

void appendInit(QStringList& out, const QVector<Row>& rows,
                const QVector<quint16>& unmapped) {
  const int n = rows.size();
  out << QStringLiteral("  initial begin");
  out << QStringLiteral("    errors = 0; checks = 0;");
  out << QStringLiteral("    M_PSEL = 1'b0; M_PADDR = 16'h0000;");
  out << QStringLiteral("    set_idle();");
  out << QStringLiteral("    #1;");
  out << QStringLiteral("    // 1) one-hot select at BASE / mid / END");
  for (int i = 0; i < n; ++i) {
    const Row& r = rows.at(i);
    const QString mask = maskLiteral(n, i);
    const quint16 mid = static_cast<quint16>(
        r.base + (static_cast<int>(r.end) - static_cast<int>(r.base)) / 2);
    out << QString("    check_sel(%1, %2); // %3 BASE")
               .arg(addrLiteral(r.base), mask, r.algorithm);
    out << QString("    check_sel(%1, %2); // %3 mid")
               .arg(addrLiteral(mid), mask, r.algorithm);
    out << QString("    check_sel(%1, %2); // %3 END")
               .arg(addrLiteral(r.end), mask, r.algorithm);
  }
  out << QStringLiteral("    // 2) response pass-through (0 and 1 both)");
  for (int i = 0; i < n; ++i) {
    const Row& r = rows.at(i);
    const QString mask = maskLiteral(n, i);
    const QString a = r.algorithm;
    const quint32 low = 0xA5A50001u + static_cast<quint32>(i);
    const quint32 high = 0x5A5A0001u + static_cast<quint32>(i);
    out << QStringLiteral("    set_idle();");
    out << QString("    PREADY_%1 = 1'b0; PRDATA_%1 = %2; "
                   "PSLVERR_%1 = 1'b1;").arg(a, reg32(low));
    out << QString("    check_resp(%1, %2, %3, 1'b0, 1'b1);")
               .arg(addrLiteral(r.base), mask, reg32(low));
    out << QStringLiteral("    set_idle();");
    out << QString("    PREADY_%1 = 1'b1; PRDATA_%1 = %2; "
                   "PSLVERR_%1 = 1'b0;").arg(a, reg32(high));
    out << QString("    check_resp(%1, %2, %3, 1'b1, 1'b0);")
               .arg(addrLiteral(r.end), mask, reg32(high));
  }
  out << QStringLiteral("    // 3) unmapped -> PREADY=1, PRDATA=0, "
                        "PSLVERR=0, no PSEL");
  if (unmapped.isEmpty()) {
    out << QStringLiteral("    // (모든 주소가 매핑되어 미매핑 주소 없음)");
  }
  out << QStringLiteral("    set_idle();");
  for (quint16 addr : unmapped) {
    out << QString("    check_unmapped(%1);").arg(addrLiteral(addr));
  }
  out << QStringLiteral("    // 4) M_PSEL=0 -> every PSEL=0, default "
                        "response");
  out << QStringLiteral("    set_idle();");
  for (const Row& r : rows) {
    out << QString("    check_nosel(%1); // %2")
               .arg(addrLiteral(r.base), r.algorithm);
  }
  out << QStringLiteral("    if (errors == 0) begin");
  out << QStringLiteral("      $display(\"RESULT: PASS (%0d checks)\", "
                        "checks);");
  out << QStringLiteral("      $finish;");
  out << QStringLiteral("    end");
  out << QStringLiteral("    $display(\"RESULT: FAIL (%0d errors / %0d "
                        "checks)\", errors, checks);");
  out << QStringLiteral("    $fatal(1, \"APB demux testbench failed\");");
  out << QStringLiteral("  end");
  out << QString();
}

}  // namespace tbd
}  // namespace apb_demux
