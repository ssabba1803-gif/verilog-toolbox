#include "parser/InitFile.h"
#include "ErrorHint.h"
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>

namespace mem {
namespace {

QString stripZeros2(const QString& w) {
  int i = 0;
  while (i < w.size() - 1 && w.at(i) == QLatin1Char('0')) { ++i; }
  return w.mid(i).toUpper();
}

}  // namespace

bool convertInitFile(const QString& path, QString& outPath, QString& error) {
  error.clear();
  const QFileInfo info(path);
  const QString ext = info.suffix().toLower();
  if (ext != QLatin1String("hex") && ext != QLatin1String("coe")) {
    error = "확장자가 .hex 또는 .coe인 파일만 변환할 수 있습니다.";
    return false;
  }
  QFile file(path);
  if (!file.open(QIODevice::ReadOnly)) {
    error = "파일을 열 수 없습니다: " + file.errorString();
    return false;
  }
  const QString text = QString::fromUtf8(file.readAll());
  file.close();
  InitValues vals;
  QString cause;
  QString action;
  const bool ok = ext == QLatin1String("hex")
      ? parseHexText(text, vals, cause, action)
      : parseCoeText(text, vals, cause, action);
  if (!ok) {
    error = cause + "\n" + toolbox::solveLine(action);
    return false;
  }
  QStringList words;
  for (const QString& w : vals.words) {
    words << stripZeros2(w).rightJustified(2, QLatin1Char('0'));
  }
  const QString targetExt = ext == QLatin1String("hex") ? "coe" : "hex";
  outPath = info.absolutePath() + "/" + info.completeBaseName() +
            "." + targetExt;
  QSaveFile out(outPath);
  if (!out.open(QIODevice::WriteOnly)) {
    error = "변환 파일을 저장할 수 없습니다: " + out.errorString();
    return false;
  }
  const QByteArray data = (targetExt == "coe" ? formatCoe(words)
                                              : formatHex(words)).toUtf8();
  if (out.write(data) != data.size() || !out.commit()) {
    error = "변환 파일 저장에 실패했습니다: " + out.errorString();
    return false;
  }
  return true;
}

}  // namespace mem
