#pragma once
#include <QFile>
#include <QString>
#include "classify/StubClassify.h"
#include "generator/StubGenerator.h"
#include "parser/StubParser.h"

namespace stubtest {

inline QString fixtureText(const QString& name) {
  QFile f(QString::fromUtf8(STUB_FIXTURE_DIR) + "/" + name);
  if (!f.open(QIODevice::ReadOnly)) { return QString(); }
  return QString::fromUtf8(f.readAll());
}

inline const stub::Port* findPort(const stub::StubDesign& d,
                                  const QString& name) {
  for (const stub::Port& p : d.ports) {
    if (p.name == name) { return &p; }
  }
  return nullptr;
}

inline stub::Mode outputMode(const stub::StubDesign& d, const QString& port) {
  return stub::settingFor(d.outputs, port).mode;
}

inline QString outputSource(const stub::StubDesign& d, const QString& port) {
  return stub::settingFor(d.outputs, port).sourceInput;
}

}  // namespace stubtest
