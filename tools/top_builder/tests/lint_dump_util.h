#pragma once
#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QtGlobal>
#include "generator/GenFormat.h"
#include "types/TopModel.h"

namespace lintdump {

inline bool writeText(const QString& path, const QString& text) {
  QFile file(path);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
    return false;
  }
  const QByteArray data = text.toUtf8();
  return file.write(data) == data.size();
}

inline QString paramListText(const QStringList& names) {
  if (names.isEmpty()) { return QString(); }
  QStringList parts;
  for (const QString& n : names) {
    parts << QStringLiteral("parameter %1 = 8").arg(n);
  }
  return " #(" + parts.join(", ") + ")";
}

inline QStringList stubParams(const top::ModuleSource& mod,
                              const QStringList& params) {
  QStringList out;
  for (const QString& p : params) {
    for (const top::InputRow& row : mod.rows) {
      if (row.bitDepth.contains(p)) { out << p; break; }
    }
  }
  return out;
}

// Stub only: declares the submodule ports the generated Top instantiates.
inline QString stubText(const top::ModuleSource& mod,
                        const QStringList& params) {
  QStringList ports;
  for (const top::InputRow& row : mod.rows) {
    const QString range = top::gen::widthRange(row.bitDepth);
    const QString tail = range.isEmpty() ? QString() : " " + range;
    ports << "  " + row.direction + tail + " " + row.signal;
  }
  QString out = "/* verilator lint_off UNUSEDSIGNAL */\n";
  out += "/* verilator lint_off UNDRIVEN */\n";
  out += "// lint stub (test scaffolding, not generated output)\n";
  out += "module " + top::gen::effectiveModuleName(mod) +
         paramListText(stubParams(mod, params)) + " (\n";
  out += ports.join(",\n") + "\n);\nendmodule\n";
  out += "/* verilator lint_on UNDRIVEN */\n";
  out += "/* verilator lint_on UNUSEDSIGNAL */\n";
  return out;
}

// CI lint job sets VERILOG_LINT_DUMP_DIR; normal ctest runs skip writing.
inline bool dumpTop(const QString& scenario, const QString& topName,
                    const QVector<top::ModuleSource>& mods,
                    const QStringList& params, const QString& code) {
  const QString root =
      QString::fromLocal8Bit(qgetenv("VERILOG_LINT_DUMP_DIR"));
  if (root.isEmpty()) { return true; }
  const QString dir = root + "/" + scenario;
  if (!QDir().mkpath(dir)) { return false; }
  if (!writeText(dir + "/" + topName + ".v", code)) { return false; }
  for (const top::ModuleSource& m : mods) {
    const QString name = top::gen::effectiveModuleName(m);
    if (!writeText(dir + "/" + name + ".v",
                   stubText(m, params))) { return false; }
  }
  return writeText(dir + "/params.txt", params.join("\n") + "\n");
}

}  // namespace lintdump
