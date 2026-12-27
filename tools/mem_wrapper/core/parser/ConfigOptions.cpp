#include "parser/ConfigParse.h"
#include "parser/ConfigInternal.h"
#include "parser/TextCheck.h"
#include <QDir>
#include <QFileInfo>

namespace mem {
namespace cfgdetail {
namespace {

bool parseIp(const Design& d, const QString& file, Config& cfg,
             QVector<SourceError>& errors) {
  QString raw = d.settings.value("ip module name").trimmed();
  if (raw.isEmpty()) { raw = QStringLiteral("blk_mem_gen"); }
  if (!isIdentifier(raw)) {
    errors << settingErr(d, file, "ip module name",
        QString("IP Module Name '%1'이(가) 올바른 모듈명이 아닙니다.")
            .arg(raw),
        "blk_mem_gen 처럼 영문/숫자/_로 된 IP 모듈명을 적으세요.");
    return false;
  }
  cfg.ipModule = raw;
  return true;
}

bool parseMode(const Design& d, const QString& file, Config& cfg,
               QVector<SourceError>& errors) {
  const QStringList tokens = splitTokens(d.settings.value("mode options"));
  QString mode;
  for (const QString& t : tokens) {
    const QString up = t.toUpper();
    const bool ok = up == "READ_FIRST" || up == "WRITE_FIRST" ||
                    up == "NO_CHANGE";
    if (!ok) {
      errors << settingErr(d, file, "mode options",
          QString("모드 옵션 '%1'을(를) 알 수 없습니다.").arg(t),
          "Mode Options에 READ_FIRST, WRITE_FIRST, NO_CHANGE 중 "
          "하나를 적으세요(빈칸이면 READ_FIRST).");
      return false;
    }
    if (!mode.isEmpty() && mode != up) {
      errors << settingErr(d, file, "mode options",
          QString("쓰기 모드가 두 개(%1, %2) 적혔습니다.").arg(mode, up),
          "READ_FIRST, WRITE_FIRST, NO_CHANGE 중 하나만 적으세요.");
      return false;
    }
    mode = up;
  }
  cfg.mode = mode.isEmpty() ? QStringLiteral("READ_FIRST") : mode;
  return true;
}

}  // namespace

bool parseOptions(const Design& d, const QString& file, Config& cfg,
                  QVector<SourceError>& errors) {
  const bool ipOk = parseIp(d, file, cfg, errors);
  const bool modeOk = parseMode(d, file, cfg, errors);
  const bool initOk = parseInitPath(d, file, cfg, errors);
  return ipOk && modeOk && initOk;
}

}  // namespace cfgdetail
}  // namespace mem
