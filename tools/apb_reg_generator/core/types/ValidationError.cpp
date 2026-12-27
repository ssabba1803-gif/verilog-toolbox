#include "types/ValidationError.h"
#include "ErrorHint.h"

namespace apb {

QString ValidationError::toText() const {
  const QString addr =
      address >= 0 ? QString("I2C %1").arg(address) : QString("I2C -");
  return QString("%1 [%2] %3 | %4 | 원인: %5 | 해결: %6")
      .arg(toolbox::errorBadge(toolbox::targetForApbSheet(sheet)), sheet,
           cell, addr, cause, action);
}

}  // namespace apb
