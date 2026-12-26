#include <QString>
#include "sim/SimTbInternal.h"

namespace apb {
namespace sim {

QString tbAddr9(int word) {
  const QString digits =
      QString("%1").arg(word, 3, 16, QLatin1Char('0')).toUpper();
  return "9'h" + digits;
}

QString tbData32(quint32 value) {
  const QString digits =
      QString("%1").arg(value, 8, 16, QLatin1Char('0')).toUpper();
  return "32'h" + digits;
}

QString tbStrb4(int strb) {
  return QString("4'b%1").arg(strb, 4, 2, QLatin1Char('0'));
}

QString hex2(int value) {
  return QStringLiteral("0x") +
      QString("%1").arg(value, 3, 16, QLatin1Char('0')).toUpper().mid(1);
}

void emitSimWrite(SimModel& model, const RtlDesign& design, int word,
                  quint32 data, int strb, QString& out) {
  out += QString("    apb_write(%1, %2, %3);\n")
             .arg(tbAddr9(word), tbData32(data), tbStrb4(strb));
  model.applyWrite(design, word, data, strb);
  out += QString("    expect_word(%1, %2);\n")
             .arg(tbAddr9(word), tbData32(model.expectedWord(design, word)));
}

bool wordUsed(const RtlDesign& design, int word) {
  for (int lane = 0; lane < kLanes; ++lane) {
    const int addr = word + lane;
    if (addr < kAddressCount && design.bytes.at(addr).used) { return true; }
  }
  return false;
}

bool wordHasProtectedBits(const RtlDesign& design, int word) {
  for (int lane = 0; lane < kLanes; ++lane) {
    const int addr = word + lane;
    if (addr >= kAddressCount) { continue; }
    const RtlByte& byte = design.bytes.at(addr);
    if (!byte.used) { continue; }
    const int mapped = simMappedMask(byte);
    if ((mapped & ~simWriteMask(byte)) != 0) { return true; }
  }
  return false;
}

}  // namespace sim
}  // namespace apb
