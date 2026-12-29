#include "sim/TbTopInternal.h"
#include <QSet>
#include <algorithm>
#include "sim/TbInternal.h"
#include "validator/SubTopRules.h"

namespace apb_demux {
namespace tbdt {
namespace {

bool mappedUnique(const DemuxResult& res, int addr) {
  if (addr < 0 || addr > 0xFFFF) { return false; }
  for (const QString& sub : res.subTops) {
    for (int idx : subrules::uniqueRows(res, sub)) {
      if (res.rows.at(idx).inRange(static_cast<quint16>(addr))) {
        return true;
      }
    }
  }
  return false;
}

void addCandidate(const DemuxResult& res, QSet<int>& seen,
                  QVector<quint16>& out, int value) {
  if (value < 0 || value > 0xFFFF) { return; }
  if (mappedUnique(res, value) || seen.contains(value)) { return; }
  seen.insert(value);
  out.append(static_cast<quint16>(value));
}

QVector<quint16> topUnmapped(const DemuxResult& res) {
  QSet<int> seen;
  QVector<quint16> out;
  for (const Row& r : res.rows) {
    if (!r.baseOk || !r.endOk || r.base > r.end) { continue; }
    const bool uniqueRow = !r.all && r.targets.size() == 1;
    if (uniqueRow) {
      addCandidate(res, seen, out, static_cast<int>(r.base) - 1);
      addCandidate(res, seen, out, static_cast<int>(r.end) + 1);
      continue;
    }
    const int mid = static_cast<int>(r.base) +
        (static_cast<int>(r.end) - static_cast<int>(r.base)) / 2;
    addCandidate(res, seen, out, r.base);
    addCandidate(res, seen, out, mid);
    addCandidate(res, seen, out, r.end);
  }
  addCandidate(res, seen, out, 0);
  addCandidate(res, seen, out, 0xFFFF);
  std::sort(out.begin(), out.end());
  return out;
}

quint16 firstAddressForSub(const DemuxResult& res, int subIdx) {
  for (const SubRow& u : uniqueSlaves(res)) {
    if (u.subIdx == subIdx) { return res.rows.at(u.rowIdx).base; }
  }
  return 0;
}

}  // namespace

void appendInit(QStringList& out, const DemuxResult& res) {
  out << QStringLiteral("  initial begin");
  out << QStringLiteral("    errors = 0; checks = 0;");
  out << QStringLiteral("    PSEL_M = 1'b0; PADDR_M = 16'h0000;");
  out << QStringLiteral("    set_idle();");
  out << QStringLiteral("    #1;");
  out << QStringLiteral("    // 1) top select at BASE / mid / END "
                        "(unique slaves)");
  const QVector<SubRow> us = uniqueSlaves(res);
  for (const SubRow& u : us) {
    const Row& r = res.rows.at(u.rowIdx);
    const QString sub = res.subTops.at(u.subIdx);
    const quint16 mid = static_cast<quint16>(
        r.base + (static_cast<int>(r.end) - static_cast<int>(r.base)) / 2);
    out << QString("    check_sel(%1, %2); // %3·%4 BASE")
               .arg(tbd::addrLiteral(r.base), maskAt(res, r.base),
                    sub, r.algorithm);
    out << QString("    check_sel(%1, %2); // %3·%4 mid")
               .arg(tbd::addrLiteral(mid), maskAt(res, mid),
                    sub, r.algorithm);
    out << QString("    check_sel(%1, %2); // %3·%4 END")
               .arg(tbd::addrLiteral(r.end), maskAt(res, r.end),
                    sub, r.algorithm);
  }
  out << QStringLiteral("    // 2) response pass-through (0 and 1 both)");
  int k = 0;
  for (const SubRow& u : us) {
    const Row& r = res.rows.at(u.rowIdx);
    const QString sub = res.subTops.at(u.subIdx);
    const QString alg = r.algorithm;
    const quint32 low = 0xA5A50001u + static_cast<quint32>(k);
    const quint32 high = 0x5A5A0001u + static_cast<quint32>(k);
    k += 1;
    out << QStringLiteral("    set_idle();");
    out << QString("    PREADY_%1 = 1'b0; PRDATA_%1 = %2; "
                   "PSLVERR_%1 = 1'b1;")
                 .arg(sub, tbd::reg32(low));
    out << QString("    check_resp(%1, %2, %3, 1'b0, 1'b1); // %4")
               .arg(tbd::addrLiteral(r.base), maskAt(res, r.base),
                    tbd::reg32(low), alg);
    out << QStringLiteral("    set_idle();");
    out << QString("    PREADY_%1 = 1'b1; PRDATA_%1 = %2; "
                   "PSLVERR_%1 = 1'b0;")
                 .arg(sub, tbd::reg32(high));
    out << QString("    check_resp(%1, %2, %3, 1'b1, 1'b0); // %4")
               .arg(tbd::addrLiteral(r.end), maskAt(res, r.end),
                    tbd::reg32(high), alg);
  }
  out << QStringLiteral("    // 3) unmapped / ALL·multi common -> "
                        "top selects none");
  const QVector<quint16> un = topUnmapped(res);
  if (un.isEmpty()) {
    out << QStringLiteral("    // (미매핑 주소 없음)");
  }
  out << QStringLiteral("    set_idle();");
  for (quint16 addr : un) {
    out << QString("    check_unmapped(%1);").arg(tbd::addrLiteral(addr));
  }
  out << QStringLiteral("    // 4) PSEL_M=0 -> every PSEL=0, responses");
  out << QStringLiteral("    set_idle();");
  for (int s = 0; s < res.subTops.size(); ++s) {
    out << QString("    check_nosel(%1); // %2")
               .arg(tbd::addrLiteral(firstAddressForSub(res, s)),
                    res.subTops.at(s));
  }
  out << QStringLiteral("    if (errors == 0) begin");
  out << QStringLiteral("      $display(\"RESULT: PASS (%0d checks)\", "
                        "checks);");
  out << QStringLiteral("      $finish;");
  out << QStringLiteral("    end");
  out << QStringLiteral("    $display(\"RESULT: FAIL (%0d errors / %0d "
                        "checks)\", errors, checks);");
  out << QStringLiteral("    $fatal(1, \"APB demux top testbench "
                        "failed\");");
  out << QStringLiteral("  end");
  out << QString();
}

}  // namespace tbdt
}  // namespace apb_demux
