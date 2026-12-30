#pragma once
#include <QString>
#include <QStringList>
#include "generator/StubGenerator.h"

namespace stub::gen {

QString regDecl(const Port& p, const QString& name);
QString portDecl(const Port& p);
// FF 출력용 임시 reg 이름. 포트 이름과 겹치지 않게 _q 뒤에 번호를 붙인다.
QString ffName(const StubDesign& d, const Port& p);
void emitSetting(QStringList& lines, const StubDesign& d, const Port& p,
                 const OutputSetting& s, const GenOptions& opt);
bool needsReg(const StubDesign& d, const Port& p, const OutputSetting& s,
              const GenOptions& opt);

}  // namespace stub::gen
