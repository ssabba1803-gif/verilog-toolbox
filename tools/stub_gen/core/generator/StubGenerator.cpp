#include "generator/StubEmit.h"
#include "parser/StubWidth.h"

namespace stub {
namespace {

const Port* findPort(const StubDesign& d, const QString& name) {
  for (const Port& p : d.ports) {
    if (p.name == name) { return &p; }
  }
  return nullptr;
}

bool usableSource(const StubDesign& d, const QString& name) {
  if (name.isEmpty()) { return false; }
  const Port* p = findPort(d, name);
  return p != nullptr && p->dir == Dir::Input;
}

QString dirWord(Dir dir) {
  if (dir == Dir::Output) { return QStringLiteral("output"); }
  if (dir == Dir::Inout) { return QStringLiteral("inout"); }
  return QStringLiteral("input");
}

// direct=true면 입력을 읽는 조합 블록(민감도 있음), 상수면 initial.
void emitConst(QStringList& lines, const Port& p, const QString& value,
               bool direct) {
  if (p.isReg && direct) {
    lines << QStringLiteral("  always @(*) begin");
    lines << QStringLiteral("    %1 = %2;").arg(p.name, value);
    lines << QStringLiteral("  end");
    return;
  }
  if (p.isReg) {
    lines << QStringLiteral("  initial %1 = %2;").arg(p.name, value);
    return;
  }
  lines << QStringLiteral("  assign %1 = %2;").arg(p.name, value);
}

void emitFf(QStringList& lines, const Port& p, const QString& src,
            const GenOptions& opt, const QString& target) {
  if (opt.reset.isEmpty()) {
    lines << QStringLiteral("  always @(posedge %1) begin").arg(opt.clock);
    lines << QStringLiteral("    %1 <= %2;").arg(target, src);
    lines << QStringLiteral("  end");
  } else {
    const QString edge = opt.resetActiveLow ? QStringLiteral("negedge")
                                            : QStringLiteral("posedge");
    lines << QStringLiteral("  always @(posedge %1 or %2 %3) begin")
                 .arg(opt.clock, edge, opt.reset);
    lines << QStringLiteral("    if (%1%2) %3 <= %4;")
                 .arg(opt.resetActiveLow ? QStringLiteral("!") : QString(),
                      opt.reset, target, zeroLiteral(p));
    lines << QStringLiteral("    else %1 <= %2;").arg(target, src);
    lines << QStringLiteral("  end");
  }
  if (!p.isReg) {
    lines << QStringLiteral("  assign %1 = %2;").arg(p.name, target);
  }
}

}  // namespace

namespace gen {

QString regDecl(const Port& p, const QString& name) {
  QString s = QStringLiteral("  reg ");
  if (p.isSigned) { s += QStringLiteral("signed "); }
  if (!p.range.isEmpty()) { s += p.range + QLatin1Char(' '); }
  return s + name + QLatin1Char(';');
}

QString portDecl(const Port& p) {
  QString s = QStringLiteral("  ") + dirWord(p.dir);
  if (p.isReg) { s += QStringLiteral(" reg"); }
  if (p.isSigned) { s += QStringLiteral(" signed"); }
  if (!p.range.isEmpty()) { s += QLatin1Char(' ') + p.range; }
  return s + QLatin1Char(' ') + p.name + QLatin1Char(';');
}

QString ffName(const StubDesign& d, const Port& p) {
  const QString base = p.name + QStringLiteral("_q");
  if (findPort(d, base) == nullptr) { return base; }
  for (int i = 2; i < 100; ++i) {
    const QString cand = base + QString::number(i);
    if (findPort(d, cand) == nullptr) { return cand; }
  }
  return base + QStringLiteral("_ff");
}

bool needsReg(const StubDesign& d, const Port& p, const OutputSetting& s,
              const GenOptions& opt) {
  if (p.isReg || s.mode != Mode::Ff1Clk) { return false; }
  if (opt.clock.isEmpty()) { return false; }
  return usableSource(d, s.sourceInput);
}

void emitSetting(QStringList& lines, const StubDesign& d, const Port& p,
                 const OutputSetting& s, const GenOptions& opt) {
  const bool ff = s.mode == Mode::Ff1Clk;
  const bool srcOk = usableSource(d, s.sourceInput);
  if (ff && !opt.clock.isEmpty() && srcOk) {
    const QString target = p.isReg ? p.name : gen::ffName(d, p);
    emitFf(lines, p, s.sourceInput, opt, target);
    return;
  }
  if (ff) {
    lines << QStringLiteral("  // %1: clock/source not selected -> fixed 0")
                 .arg(p.name);
    emitConst(lines, p, zeroLiteral(p), false);
    return;
  }
  if (s.mode == Mode::One) {
    emitConst(lines, p, oneLiteral(p), false);
    return;
  }
  if (s.mode == Mode::Direct && srcOk) {
    emitConst(lines, p, s.sourceInput, true);
    return;
  }
  emitConst(lines, p, zeroLiteral(p), false);
}

}  // namespace gen
}  // namespace stub
