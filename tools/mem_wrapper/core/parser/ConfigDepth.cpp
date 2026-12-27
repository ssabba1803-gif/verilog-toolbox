#include "parser/ConfigParse.h"
#include "parser/ConfigInternal.h"
#include "parser/TextCheck.h"

namespace mem {
namespace cfgdetail {

bool parseDepth(const Design& d, const QString& file, Config& cfg,
                QVector<SourceError>& errors) {
  const QString raw = d.settings.value("depth").trimmed();
  if (!isAllDigits(raw)) {
    errors << settingErr(d, file, "depth",
        QString("Depth 값 '%1'을(를) 정수로 읽을 수 없습니다.")
            .arg(raw.isEmpty() ? QStringLiteral("(빈칸)") : raw),
        "Depth를 2 ~ 1,048,576 사이의 정수로 적으세요.");
    return false;
  }
  const qlonglong v = raw.toLongLong();
  if (v < kMinDepth || v > kMaxDepth) {
    errors << settingErr(d, file, "depth",
        QString("Depth %1이(가) 범위를 벗어났습니다(2 ~ 1,048,576).").arg(v),
        "Depth를 2 ~ 1,048,576 사이의 정수로 적으세요.");
    return false;
  }
  cfg.depth = v;
  return true;
}

bool parseWidth(const Design& d, const QString& file, Config& cfg,
                QVector<SourceError>& errors) {
  const QString raw = d.settings.value("width").trimmed();
  if (!isAllDigits(raw)) {
    errors << settingErr(d, file, "width",
        QString("Width 값 '%1'을(를) 정수로 읽을 수 없습니다.")
            .arg(raw.isEmpty() ? QStringLiteral("(빈칸)") : raw),
        "Width를 1 ~ 1024 사이의 정수로 적으세요.");
    return false;
  }
  const int v = raw.toInt();
  if (v < kMinWidth || v > kMaxWidth) {
    errors << settingErr(d, file, "width",
        QString("Width %1이(가) 범위를 벗어났습니다(1 ~ 1024).").arg(v),
        "Width를 1 ~ 1024 사이의 정수로 적으세요.");
    return false;
  }
  cfg.width = v;
  return true;
}

}  // namespace cfgdetail
}  // namespace mem
