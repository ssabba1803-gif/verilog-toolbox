#include "builder/InstanceOptions.h"

namespace top {

QStringList effectiveInstanceNames(int index, const QString& moduleName,
                                   const InstanceOptions& opt) {
  const int count = opt.count < 1 ? 1
      : (opt.count > kMaxInstancesPerModule ? kMaxInstancesPerModule
                                            : opt.count);
  QStringList out;
  for (int slot = 0; slot < count; ++slot) {
    const QString custom = opt.names.value(slot).trimmed();
    const QString autoName = autoInstanceName(index, moduleName, slot, count);
    out << (custom.isEmpty() ? autoName : custom);
  }
  return out;
}

}  // namespace top
