#pragma once
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QString>
#include <string>
#include "api/HierarchyExtractor.h"

namespace r6util {

inline bool writeFile(const QString& dir, const QString& rel,
                      const std::string& text) {
  const QString path = dir + "/" + rel;
  QDir().mkpath(QFileInfo(path).absolutePath());
  QFile f(path);
  if (!f.open(QIODevice::WriteOnly)) { return false; }
  const qint64 n = static_cast<qint64>(text.size());
  return f.write(text.data(), n) == n;
}

inline hv::ScanConfig dirConfig(const QString& dir,
                                const std::string& top = "") {
  hv::ScanConfig cfg;
  cfg.inputs = {dir.toStdString()};
  cfg.topModule = top;
  return cfg;
}

}  // namespace r6util
