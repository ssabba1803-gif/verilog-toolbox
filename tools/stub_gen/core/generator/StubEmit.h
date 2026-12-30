#pragma once
#include <QString>
#include <QStringList>
#include "generator/StubGenerator.h"

namespace stub::gen {

QString regDecl(const Port& p, const QString& name);
QString portDecl(const Port& p);
void emitSetting(QStringList& lines, const StubDesign& d, const Port& p,
                 const OutputSetting& s, const GenOptions& opt);
bool needsReg(const StubDesign& d, const Port& p, const OutputSetting& s,
              const GenOptions& opt);

}  // namespace stub::gen
