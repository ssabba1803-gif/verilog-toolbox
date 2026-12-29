#include "parser/ConfigParse.h"
#include "parser/InitFile.h"
#include <QFile>
#include <QFileInfo>

namespace mem {
namespace {
// 초기값 파일 상한: 너무 큰 파일은 통째로 읽지 않는다.
constexpr qint64 kMaxInitFileBytes = 32 * 1024 * 1024;
}  // namespace

bool loadInit(const Config& cfg, const QString& file, int row,
              QStringList& words, QVector<SourceError>& errors) {
  words.clear();
  if (cfg.memoryType != QLatin1String("ROM")) { return true; }
  const QString whereName = QFileInfo(cfg.initPath).fileName();
  const QFileInfo info(cfg.initPath);
  if (info.exists() && info.size() > kMaxInitFileBytes) {
    errors << excelErr(file, row, "Init File",
        QString("초기값 파일 '%1'이(가) 너무 큽니다(%2MB 초과).")
            .arg(whereName).arg(kMaxInitFileBytes / (1024 * 1024)),
        "Depth에 맞게 초기값을 줄이거나 파일을 나누세요.");
    return false;
  }
  QFile in(cfg.initPath);
  if (!in.open(QIODevice::ReadOnly)) {
    errors << excelErr(file, row, "Init File",
        QString("초기값 파일을 열 수 없습니다: %1")
            .arg(in.errorString()),
        "파일 권한과 다른 프로그램의 잠금 여부를 확인하세요.");
    return false;
  }
  const QString text = QString::fromUtf8(in.readAll());
  in.close();
  InitValues parsed;
  QString cause;
  QString action;
  bool tooMany = false;
  const int maxWords = cfg.depth > 0 ? cfg.depth : -1;
  const bool extHex = info.suffix().toLower() == QLatin1String("hex");
  const bool ok = extHex ? parseHexText(text, parsed, cause, action,
                                        maxWords, &tooMany)
                         : parseCoeText(text, parsed, cause, action,
                                        maxWords, &tooMany);
  if (tooMany) {
    errors << excelErr(file, row, "Init File",
        QString("초기값 파일 '%1'의 값이 Depth %2보다 많습니다.")
            .arg(whereName).arg(cfg.depth),
        QString("Depth와 같은 수(최대 %1개)의 초기값만 넣으세요.")
            .arg(cfg.depth));
    return false;
  }
  if (!ok) {
    errors << excelErr(file, row, "Init File",
        QString("초기값 파일 '%1': %2").arg(whereName, cause), action);
    return false;
  }
  if (parsed.words.size() != cfg.depth) {
    errors << excelErr(file, row, "Init File",
        QString("초기값 개수 %1개가 Depth %2와 다릅니다.")
            .arg(parsed.words.size()).arg(cfg.depth),
        QString("Depth와 같은 수의 초기값을 넣거나 Depth를 %1로 바꾸세요.")
            .arg(parsed.words.size()));
    return false;
  }
  QStringList norm = parsed.words;
  if (!normalizeWords(norm, cfg.width, cause)) {
    errors << excelErr(file, row, "Init File", cause,
        "Width 비트 안의 16진수로 적으세요.");
    return false;
  }
  words = norm;
  return true;
}

}  // namespace mem
