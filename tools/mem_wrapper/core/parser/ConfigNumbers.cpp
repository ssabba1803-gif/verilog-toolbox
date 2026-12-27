#include "parser/ConfigParse.h"
#include "parser/ConfigInternal.h"
#include "parser/TextCheck.h"

namespace mem {

int addrWidthFor(qlonglong depth) {
  int aw = 0;
  qlonglong cap = 1;
  while (cap < depth) {
    ++aw;
    cap <<= 1;
  }
  return aw;
}

namespace cfgdetail {
namespace {

bool parseAddrWidth(const Design& d, const QString& file, Config& cfg,
                    QVector<SourceError>& errors, bool sizesOk) {
  if (!sizesOk) { return false; }
  const int need = addrWidthFor(cfg.depth);
  const QString raw = d.settings.value("addr width").trimmed();
  if (raw.isEmpty() || raw.compare("auto", Qt::CaseInsensitive) == 0) {
    cfg.addrWidth = need;
    return true;
  }
  if (!isAllDigits(raw) || raw.toInt() != need) {
    errors << settingErr(d, file, "addr width",
        QString("Addr Width '%1'이(가) Depth %2로 계산한 %3과 다릅니다.")
            .arg(raw).arg(cfg.depth).arg(need),
        "Addr Width를 비우거나 auto로 두면 Depth에서 자동 계산합니다.");
    return false;
  }
  cfg.addrWidth = need;
  return true;
}

}  // namespace

bool parseSizes(const Design& d, const QString& file, Config& cfg,
                QVector<SourceError>& errors) {
  const bool depthOk = parseDepth(d, file, cfg, errors);
  const bool widthOk = parseWidth(d, file, cfg, errors);
  const bool addrOk = parseAddrWidth(d, file, cfg, errors,
                                     depthOk && widthOk);
  return depthOk && widthOk && addrOk;
}

}  // namespace cfgdetail
}  // namespace mem
