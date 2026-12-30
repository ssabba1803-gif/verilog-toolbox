#include "classify/StubClassify.h"

namespace stub {
namespace {

QStringList partnerNames(const QString& outName) {
  QStringList cands;
  if (outName.endsWith(QStringLiteral("_o"))) {
    cands << outName.left(outName.size() - 2) + QStringLiteral("_i");
  }
  if (outName.endsWith(QStringLiteral("_out"))) {
    cands << outName.left(outName.size() - 4) + QStringLiteral("_in");
  }
  if (outName.startsWith(QStringLiteral("o_"))) {
    cands << QStringLiteral("i_") + outName.mid(2);
  }
  if (outName.startsWith(QStringLiteral("out_"))) {
    cands << QStringLiteral("in_") + outName.mid(4);
  }
  if (outName.endsWith(QStringLiteral("out")) && outName.size() > 3) {
    cands << outName.left(outName.size() - 3) + QStringLiteral("in");
  }
  return cands;
}

const Port* findInput(const QVector<Port>& ports, const QString& name) {
  for (const Port& p : ports) {
    if (p.dir == Dir::Input && p.name == name) { return &p; }
  }
  return nullptr;
}

}  // namespace

QString videoPartner(const QString& outName, const QVector<Port>& ports) {
  for (const QString& cand : partnerNames(outName)) {
    if (clockScoreOf(cand) >= 0 || resetScoreOf(cand) >= 0) { continue; }
    if (findInput(ports, cand) != nullptr) { return cand; }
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
