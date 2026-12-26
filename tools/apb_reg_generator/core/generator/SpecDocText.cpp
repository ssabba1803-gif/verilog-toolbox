#include "generator/SpecDocInternal.h"
#include <QStringList>

namespace apb {
namespace specdoc {

QString htmlEscape(const QString& text) {
  QString out;
  out.reserve(text.size() + 8);
  for (const QChar c : text) {
    if (c == QLatin1Char('&')) { out += QStringLiteral("&amp;"); }
    else if (c == QLatin1Char('<')) { out += QStringLiteral("&lt;"); }
    else if (c == QLatin1Char('>')) { out += QStringLiteral("&gt;"); }
    else if (c == QLatin1Char('"')) { out += QStringLiteral("&quot;"); }
    else if (c == QLatin1Char('\'')) { out += QStringLiteral("&#39;"); }
    else { out += c; }
  }
  return out;
}

QString mdCell(const QString& text) {
  QString out = htmlEscape(text);
  out.replace(QLatin1Char('|'), QStringLiteral("\\|"));
  out.replace(QLatin1Char('\n'), QLatin1Char(' '));
  return out;
}

QStringList ruleLines() {
  QStringList lines;
  lines << "PADDR word byte offset = (I2C_addr / 4) * 4, 0x000..0x1FC "
           "(512 bytes = 128 x 32-bit words).";
  lines << "Byte lane = I2C_addr % 4, little-endian APB word: "
           "lane 0=bits[7:0], 1=[15:8], 2=[23:16], 3=[31:24].";
  lines << "Example: I2C addr 0..3 = AA,BB,CC,DD  <->  APB word 0xDDCCBBAA.";
  lines << "Input signals (Signal Connection = input) are big-endian across "
           "I2C byte addresses (MSB byte at the lower address).";
  lines << "Read Only: O = read-only (writes ignored), X = writable, "
           "- = reserved/unmapped. Init = byte reset value.";
  return lines;
}

}  // namespace specdoc
}  // namespace apb
