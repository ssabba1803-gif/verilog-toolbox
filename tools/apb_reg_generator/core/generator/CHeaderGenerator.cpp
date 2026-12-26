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
      moduleName);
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
  const QString guard = cheader::macroIdent(moduleName + "_REGS_H");
  QStringList out;
  out << headerComment(moduleName);
  out << QString("#ifndef %1").arg(guard);
  out << QString("#define %1").arg(guard);
  out << "";
  out << "#include <stdint.h>";
  out << "";
  out << cheader::registerSection(design,
                                  cheader::macroIdent(moduleName));
  out << "";
  out << cheader::signalSection(design, cheader::macroIdent(moduleName));
  out << "";
  out << QString("#endif /* %1 */").arg(guard);
  return out.join("\n") + "\n";
}

}  // namespace apb
