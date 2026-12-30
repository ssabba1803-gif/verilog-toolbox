#include "backend/StubAppController.h"
#include "classify/StubClassify.h"

bool StubAppController::isInputPort(const QString& name) const {
  for (const stub::Port& p : design_.ports) {
    if (p.dir == stub::Dir::Input && p.name == name) { return true; }
  }
  return false;
}

stub::OutputSetting* StubAppController::settingOf(const QString& port) {
  for (stub::OutputSetting& s : design_.outputs) {
    if (s.port == port) { return &s; }
  }
  return nullptr;
}

void StubAppController::setClockName(const QString& name) {
  if (!hasFile_) { return; }
  const QString n = name.trimmed();
  if (!n.isEmpty() && !isInputPort(n)) { return; }
  clock_ = n;
  regenerate();
  pushUi();
}

void StubAppController::setResetName(const QString& name) {
  if (!hasFile_) { return; }
  const QString n = name.trimmed();
  if (!n.isEmpty() && !isInputPort(n)) { return; }
  reset_ = n;
  resetActiveLow_ = stub::resetLooksActiveLow(n);
  regenerate();
  pushUi();
}

void StubAppController::setOutputMode(const QString& port,
                                      const QString& mode) {
  if (!hasFile_) { return; }
  stub::OutputSetting* s = settingOf(port);
  if (s == nullptr) { return; }
  bool ok = false;
  const stub::Mode m = stub::modeFromKey(mode, &ok);
  if (!ok) { return; }
  s->mode = m;
  s->autoDetected = false;
  const bool needsSrc = m == stub::Mode::Ff1Clk || m == stub::Mode::Direct;
  if (!needsSrc || !s->sourceInput.isEmpty()) {
    regenerate();
    pushUi();
    return;
  }
  const QString partner = stub::videoPartner(port, design_.ports);
  if (!partner.isEmpty()) {
    s->sourceInput = partner;
  } else {
    for (const stub::Port& p : design_.ports) {
      if (p.dir != stub::Dir::Input) { continue; }
      s->sourceInput = p.name;
      break;
    }
  }
  regenerate();
  pushUi();
}

void StubAppController::setOutputInput(const QString& port,
                                       const QString& input) {
  if (!hasFile_) { return; }
  const QString in = input.trimmed();
  if (!in.isEmpty() && !isInputPort(in)) { return; }
  stub::OutputSetting* s = settingOf(port);
  if (s == nullptr) { return; }
  s->sourceInput = in;
  s->autoDetected = false;
  regenerate();
  pushUi();
}
