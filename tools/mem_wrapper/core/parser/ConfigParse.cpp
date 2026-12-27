#include "parser/ConfigParse.h"
#include "parser/ConfigInternal.h"
#include "parser/TextCheck.h"
#include "roles/RoleTable.h"

namespace mem {
namespace cfgdetail {

bool parseModule(const Design& d, const QString& file, Config& cfg,
                 QVector<SourceError>& errors) {
  const QString name = d.settings.value("module name").trimmed();
  if (name.isEmpty()) {
    errors << settingErr(d, file, "module name", "모듈명이 비어 있습니다.",
        "Memory Config의 Module Name 칸에 모듈 이름을 적으세요.");
    return false;
  }
  if (!isIdentifier(name)) {
    errors << settingErr(d, file, "module name",
        QString("모듈명 '%1'이(가) 올바른 Verilog 식별자가 아닙니다.")
            .arg(name),
        "영문/숫자/_만 쓰고 숫자로 시작하지 않게, 키워드는 피하세요.");
    return false;
  }
  cfg.moduleName = name;
  return true;
}

bool parseType(const Design& d, const QString& file, Config& cfg,
               QVector<SourceError>& errors) {
  const QString raw = d.settings.value("memory type").trimmed().toUpper();
  if (!memoryTypeKnown(raw)) {
    const QString shown = raw.isEmpty() ? QStringLiteral("(빈칸)") : raw;
    errors << settingErr(d, file, "memory type",
        QString("메모리 종류 '%1'을(를) 지원하지 않습니다.").arg(shown),
        "Memory Type 값을 " + memoryTypesList() + " 중 하나로 적으세요.");
    return false;
  }
  cfg.memoryType = raw;
  return true;
}

}  // namespace cfgdetail

bool parseConfig(const Design& d, const QString& file, Config& cfg,
                 QVector<SourceError>& errors) {
  cfg = Config();
  errors.clear();
  for (auto it = d.settings.constBegin(); it != d.settings.constEnd();
       ++it) {
    if (cfgdetail::knownKeys().contains(it.key())) { continue; }
    errors << cfgdetail::settingErr(d, file, it.key(),
        QString("알 수 없는 설정 이름 '%1'입니다.").arg(it.key()),
        "Setting 열에 Memory Config 시트의 설정 이름만 적으세요.");
  }
  const bool modOk = cfgdetail::parseModule(d, file, cfg, errors);
  const bool typeOk = cfgdetail::parseType(d, file, cfg, errors);
  if (!typeOk) { return false; }
  const bool sizeOk = cfgdetail::parseSizes(d, file, cfg, errors);
  const bool optOk = cfgdetail::parseOptions(d, file, cfg, errors);
  return errors.isEmpty() && modOk && sizeOk && optOk;
}

}  // namespace mem
