#include "parser/ConfigInternal.h"

namespace mem {
namespace cfgdetail {

const QStringList& knownKeys() {
  static const QStringList kKeys = {
      QStringLiteral("module name"), QStringLiteral("memory type"),
      QStringLiteral("depth"), QStringLiteral("width"),
      QStringLiteral("addr width"), QStringLiteral("init file"),
      QStringLiteral("ip module name"), QStringLiteral("mode options")};
  return kKeys;
}

SourceError settingErr(const Design& d, const QString& file,
                       const QString& key, const QString& cause,
                       const QString& action) {
  SourceError e = excelErr(file, d.settingRows.value(key, 0),
                           QStringLiteral("Memory Config"), cause, action);
  e.target = toolbox::ErrorTarget::ExcelFile;
  return e;
}

}  // namespace cfgdetail
}  // namespace mem
