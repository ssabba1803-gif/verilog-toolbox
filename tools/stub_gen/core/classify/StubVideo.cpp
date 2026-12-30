#include "classify/StubClassify.h"

namespace stub {
namespace {

QString baseName(const QString& outName) {
  QString b = outName;
  if (b.endsWith(QStringLiteral("_out"))) { b.chop(4); }
  else if (b.endsWith(QStringLiteral("_o"))) { b.chop(2); }
  else if (b.endsWith(QStringLiteral("_q"))) { b.chop(2); }
  else if (b.endsWith(QStringLiteral("_d"))) { b.chop(2); }
  else if (b.startsWith(QStringLiteral("out_"))) { b = b.mid(4); }
  else if (b.startsWith(QStringLiteral("o_"))) { b = b.mid(2); }
  else if (b.endsWith(QStringLiteral("out")) && b.size() > 3) { b.chop(3); }
  else { return QString(); }
  return b;
}

QStringList partnerNames(const QString& outName) {
  QStringList cands;
  if (outName.endsWith(QStringLiteral("_o"))) {
    const QString base = outName.left(outName.size() - 2);
    cands << base + QStringLiteral("_i") << base + QStringLiteral("_in");
  }
  if (outName.endsWith(QStringLiteral("_out"))) {
    const QString base = outName.left(outName.size() - 4);
    cands << base + QStringLiteral("_in") << base;
  }
  if (outName.startsWith(QStringLiteral("o_"))) {
    const QString base = outName.mid(2);
    cands << QStringLiteral("i_") + base << base;
  }
  if (outName.startsWith(QStringLiteral("out_"))) {
    const QString base = outName.mid(4);
    cands << QStringLiteral("in_") + base << base;
  }
  if (outName.endsWith(QStringLiteral("out")) && outName.size() > 3) {
    cands << outName.left(outName.size() - 3) + QStringLiteral("in");
  }
  const QString base = baseName(outName);
  if (!base.isEmpty() && !cands.contains(base)) { cands << base; }
  return cands;
}

const Port* findInput(const QVector<Port>& ports, const QString& name) {
  for (const Port& p : ports) {
    if (p.dir == Dir::Input && p.name == name) { return &p; }
  }
  return nullptr;
}

bool widthClash(const QVector<Port>& ports, const QString& outName,
                const Port& in) {
  if (in.widthBits <= 0) { return false; }
  for (const Port& p : ports) {
    if (p.dir != Dir::Output || p.name != outName) { continue; }
    return p.widthBits > 0 && p.widthBits != in.widthBits;
  }
  return false;
}

}  // namespace

QString videoPartner(const QString& outName, const QVector<Port>& ports) {
  for (const QString& cand : partnerNames(outName)) {
    if (clockScoreOf(cand) >= 0 || resetScoreOf(cand) >= 0) { continue; }
    const Port* in = findInput(ports, cand);
    if (in == nullptr) { continue; }
    if (widthClash(ports, outName, *in)) { continue; }
    return cand;
  }
  return QString();
}

void classifyDefaults(StubDesign& design) {
  design.autoResetActiveLow = true;
  design.autoReset = detectReset(design.ports,
                                 &design.autoResetActiveLow);
  design.autoClock = detectClock(design.ports);
  design.clockCandidates.clear();
  design.resetCandidates.clear();
  for (const Port& p : design.ports) {
    if (p.dir != Dir::Input) { continue; }
    if (clockScoreOf(p.name) >= 0) { design.clockCandidates << p.name; }
    if (resetScoreOf(p.name) >= 0) { design.resetCandidates << p.name; }
  }
  design.apbDetected = isApbDesign(design.ports);
  design.outputs.clear();
  for (const Port& p : design.ports) {
    if (p.dir != Dir::Output) { continue; }
    OutputSetting s;
    s.port = p.name;
    const QString partner = videoPartner(p.name, design.ports);
    const bool apbData = isApbPrdataName(p.name) ||
                         isApbPslverrName(p.name);
    if (isApbPreadyName(p.name)) {
      s.mode = Mode::One;
    } else if (!partner.isEmpty() && !apbData &&
               !design.autoClock.isEmpty()) {
      s.mode = Mode::Ff1Clk;
      s.sourceInput = partner;
    } else {
      s.mode = Mode::Zero;
    }
    design.outputs << s;
  }
}

}  // namespace stub
