#include "generator/CHeaderGenerator.h"
#include <QStringList>
#include "generator/CHeaderInternal.h"

namespace apb {
namespace {

QString headerComment(const QString& moduleName) {
  QStringList lines;
  lines << "/* ----------------------------------------------------------"
           "-------";
  lines << QString(" * %1 - APB4 register map C99 header (generated)").arg(
      cheader::commentSafe(moduleName));
  lines << " * DO NOT EDIT BY HAND: regenerate from the Excel map.";
  lines << " *";
  lines << " * Address model:";
  lines << " *   PADDR word byte offset = (I2C_addr / 4) * 4 (0x000..0x1FC)";
  lines << " *   Byte lane = I2C_addr % 4, APB word is little-endian:";
  lines << " *     lane 0->[7:0], 1->[15:8], 2->[23:16], 3->[31:24]";
  lines << " *     (I2C addr 0..3 = AA,BB,CC,DD  <->  APB word 0xDDCCBBAA)";
  lines << " *   _ADDR  : PADDR word byte offset";
  lines << " *   _SHIFT : first bit position inside the 32-bit APB word";
  lines << " *   _MASK  : bit mask inside the 32-bit APB word";
  lines << " *   _INIT  : reset value shifted into the 32-bit APB word";
  lines << " *   _RO    : 1 when APB writes are ignored (O or input bits)";
  lines << " *   _W1C   : bits cleared by writing 1 (write 1 to clear)";
  lines << " *   _RC    : bits cleared by reading (read to clear)";
  lines << " *   _INIT  : reset value (Reset column, or Initial Value DEC)";
  lines << " * Access values: RW read/write, RO read-only,";
  lines << " *   W1C write-1-to-clear, RC read-to-clear.";
  lines << " * Input signals (direction = input) are assembled big-endian";
  lines << " * across I2C byte addresses: the signal MSB byte is at the";
  lines << " * lower I2C address, so its bytes appear reversed inside the";
  lines << " * little-endian APB word. Check _MASK/_SHIFT per segment.";
  lines << " * ----------------------------------------------------------"
           "------- */";
  return lines.join("\n");
}
}  // namespace

QString CHeaderGenerator::generate(const RtlDesign& design,
                                   const QString& moduleName) {
  const QString guard = cheader::c99Prefix(moduleName + "_REGS_H");
  const QString prefix = cheader::c99Prefix(moduleName);
  QStringList out;
  out << headerComment(moduleName);
  out << QString("#ifndef %1").arg(guard);
  out << QString("#define %1").arg(guard);
  out << "";
  out << "#include <stdint.h>";
  out << "";
  out << cheader::registerSection(design, prefix);
  out << "";
  out << cheader::signalSection(design, prefix);
  out << "";
  out << QString("#endif /* %1 */").arg(guard);
  return out.join("\n") + "\n";
}

namespace cheader {
QSet<QString> usedMacroBases(const QString& prefix, const RtlDesign& design) {
  QSet<QString> used;
  for (int a = 0; a < kAddressCount; ++a) {
    if (!design.bytes.at(a).used) { continue; }
    used.insert(QString("%1_BYTE_%2")
                    .arg(prefix).arg(a, 3, 10, QLatin1Char('0')));
  }
  return used;
}
QString uniqueSignalIdent(const QString& prefix, const QString& rawName,
                          const QList<int>& words, QSet<QString>& used) {
  const QString base = macroIdent(rawName);
  for (int n = 1;; ++n) {
    const QString cand = n == 1 ? base : QString("%1_%2").arg(base).arg(n);
    QStringList bases;
    for (const int w : words) {
      QString b = prefix + "_" + cand;
      if (words.size() > 1) { b += "_W" + hexOffset3(w).mid(2); }
      bases << b;
    }
    bool clash = false;
    for (const QString& b : bases) { clash = clash || used.contains(b); }
    if (clash) { continue; }
    for (const QString& b : bases) { used.insert(b); }
    return cand;
  }
}
}  // namespace cheader

}  // namespace apb
