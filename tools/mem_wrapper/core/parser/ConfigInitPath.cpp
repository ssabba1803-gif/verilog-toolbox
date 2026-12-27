#include "parser/ConfigParse.h"
#include "parser/ConfigInternal.h"
#include <QDir>
#include <QFileInfo>

namespace mem {
namespace cfgdetail {

bool parseInitPath(const Design& d, const QString& file, Config& cfg,
                   QVector<SourceError>& errors) {
  const QString raw = d.settings.value("init file").trimmed();
  cfg.initFileRaw = raw;
  if (cfg.memoryType != QLatin1String("ROM") && raw.isEmpty()) {
    return true;
  }
  if (cfg.memoryType != QLatin1String("ROM")) {
    errors << settingErr(d, file, "init file",
        "Init File은 ROM에서만 사용합니다.",
        "SRAM/SDRAM/DRAM이면 Init File 칸을 비우세요.");
    return false;
  }
  if (raw.isEmpty()) {
    errors << settingErr(d, file, "init file",
        "ROM인데 Init File이 비어 있습니다.",
        "Init File 칸에 .hex 또는 .coe 파일 경로를 적으세요.");
    return false;
  }
  const QString ext = QFileInfo(raw).suffix().toLower();
  if (ext != "hex" && ext != "coe") {
    errors << settingErr(d, file, "init file",
        QString("Init File '%1'의 확장자가 .hex 또는 .coe가 아닙니다.")
            .arg(raw),
        "ROM 초기값 파일은 .hex 또는 .coe를 넣으세요.");
    return false;
  }
  const QFileInfo in(raw);
  const QString base = QFileInfo(d.sourcePath).absolutePath();
  cfg.initPath = in.isAbsolute() ? in.absoluteFilePath()
                                 : QDir(base).filePath(raw);
  if (!QFileInfo::exists(cfg.initPath)) {
    errors << settingErr(d, file, "init file",
        QString("초기값 파일을 찾을 수 없습니다: %1").arg(raw),
        "Init File에 .xlsx와 같은 폴더 기준 경로(또는 절대 경로)를 적으세요.");
    return false;
  }
  return true;
}

}  // namespace cfgdetail
}  // namespace mem
