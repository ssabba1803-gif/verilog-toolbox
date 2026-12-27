#pragma once
#include <QDir>
#include <QFile>
#include <QString>

namespace memtest {

inline bool writeTextFile(const QString& path, const QString& text) {
  QFile file(path);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
    return false;
  }
  const QByteArray data = text.toUtf8();
  return file.write(data) == data.size();
}

// CI lint job sets VERILOG_LINT_DUMP_DIR; normal ctest runs skip writing.
inline bool dumpMem(const QString& subDir, const QString& fileName,
                    const QString& text) {
  const QString root =
      QString::fromLocal8Bit(qgetenv("VERILOG_LINT_DUMP_DIR"));
  if (root.isEmpty()) { return true; }
  const QString dir = root + "/" + subDir;
  if (!QDir().mkpath(dir)) { return false; }
  return writeTextFile(dir + "/" + fileName, text);
}

}  // namespace memtest
