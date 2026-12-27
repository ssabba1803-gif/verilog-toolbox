#pragma once
#include <QString>
#include "types/MemTypes.h"

namespace memtest {

inline QString fixture(const char* name) {
  return QString::fromUtf8(MEM_FIXTURE_DIR) + "/" + name;
}

inline void set(mem::Design& d, const QString& key, const QString& val) {
  d.settings.insert(key, val);
}

inline void port(mem::Design& d, const QString& dir, int w,
                 const QString& sig, const QString& role) {
  mem::RawPort p;
  p.direction = dir;
  p.bitDepth = QString::number(w);
  p.signal = sig;
  p.role = role;
  p.row = 2 + d.rawPorts.size();
  d.rawPorts << p;
}

inline mem::Design base(const QString& type, const QString& module,
                        int depth, int width, const QString& mode = "") {
  mem::Design d;
  d.sourcePath = "/tmp/" + module + ".xlsx";
  set(d, "module name", module);
  set(d, "memory type", type);
  set(d, "depth", QString::number(depth));
  set(d, "width", QString::number(width));
  set(d, "addr width", "auto");
  set(d, "ip module name", "blk_mem_gen");
  if (!mode.isEmpty()) { set(d, "mode options", mode); }
  return d;
}

inline bool hasError(const mem::MemResult& r, const QString& needle) {
  for (const mem::SourceError& e : r.errors) {
    if (e.cause.contains(needle)) { return true; }
  }
  return false;
}

inline QString errorCauses(const mem::MemResult& r) {
  QStringList out;
  for (const mem::SourceError& e : r.errors) { out << e.cause; }
  return out.join(" | ");
}

}  // namespace memtest
