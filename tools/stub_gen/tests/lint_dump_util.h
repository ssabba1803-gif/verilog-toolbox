#pragma once
#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QString>
#include <QtGlobal>

namespace stubgenlint {

inline bool writeText(const QString& path, const QString& text) {
  QFile file(path);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
    return false;
  }
  const QByteArray data = text.toUtf8();
  return file.write(data) == data.size();
}

// CI lint job sets VERILOG_LINT_DUMP_DIR; normal ctest runs skip writing.
inline bool dumpModule(const QString& name, const QString& code) {
  const QString root =
      QString::fromLocal8Bit(qgetenv("VERILOG_LINT_DUMP_DIR"));
  if (root.isEmpty()) { return true; }
  if (!QDir().mkpath(root)) { return false; }
  return writeText(root + "/" + name + ".v", code);
}

}  // namespace stubgenlint
