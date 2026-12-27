#include <QStringList>
#include "generator/VerilogInternal.h"
#include "generator/VerilogParts.h"

namespace apb::verilog {

bool hasAdvancedAccess(const RtlDesign& design) {
  for (const RtlByte& byte : design.bytes) {
    if (!byte.used) { continue; }
    if (w1cMask(byte) != 0 || rcMask(byte) != 0) { return true; }
    if (inputSetMask(byte) != 0) { return true; }
  }
  return false;
}

// W1C(1 쓰면 0) · RC(읽으면 0) · Reset 값을 반영한 always 블록.
QString accessWriteBlock(const RtlDesign& design) {
  QStringList resets;
  for (int a = 0; a < kAddressCount; ++a) {
    const RtlByte& byte = design.bytes.at(a);
    if (!usesStorage(byte)) { continue; }
    resets << QString("      %1 <= %2;")
                  .arg(storageName(a), hex8(byte.initial));
  }
  const QString wCases = advancedWriteCases(design);
  const QString rCases = advancedReadCases(design);
  const QString sets = advancedInputSets(design);
  QStringList lines;
  lines << "  // ---- APB4 access: RW/RO/W1C/RC, Reset ----";
  lines << "  always @(posedge PCLK or negedge PRESETn) begin";
  lines << "    if (!PRESETn) begin";
  lines << resets;
  lines << "    end else begin";
  if (!wCases.isEmpty()) {
    lines << "      if (PSEL && PENABLE && PWRITE) begin";
    lines << "        case (PADDR)";
    lines << wCases;
    lines << "          default: begin end";
    lines << "        endcase";
    lines << "      end";
  }
  if (!rCases.isEmpty()) {
    lines << "      if (PSEL && PENABLE && !PWRITE) begin";
    lines << "        case (PADDR)";
    lines << rCases;
    lines << "          default: begin end";
    lines << "        endcase";
    lines << "      end";
  }
  if (!sets.isEmpty()) { lines << sets; }
  lines << "    end";
  lines << "  end";
  return lines.join("\n");
}

}  // namespace apb::verilog
