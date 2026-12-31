#include <QDir>
#include <QFileInfo>
#include <QUrl>
#include <QVariantList>
#include <QVariantMap>
#include "backend/StubAppController.h"
#include "classify/StubClassify.h"
#include "generator/StubGenerator.h"

namespace {

QVariantList optionsFrom(const QStringList& names, bool addNone) {
  QVariantList list;
  if (addNone) {
    QVariantMap none;
    none.insert("name", QString());
    none.insert("label", QStringLiteral("(없음)"));
    list.append(none);
  }
  for (const QString& n : names) {
    QVariantMap m;
    m.insert("name", n);
    m.insert("label", n);
    list.append(m);
  }
  return list;
}

QVariantList outputsToVariant(const stub::StubDesign& d) {
  QVariantList list;
  for (const stub::Port& p : d.ports) {
    if (p.dir != stub::Dir::Output) { continue; }
    const stub::OutputSetting s = stub::settingFor(d.outputs, p.name);
    QVariantMap m;
    m.insert("name", p.name);
    m.insert("widthText", p.range.isEmpty() ? QStringLiteral("1") : p.range);
    m.insert("widthBits", p.widthBits);
    m.insert("isReg", p.isReg);
    m.insert("mode", stub::modeKey(s.mode));
    m.insert("modeLabel", stub::modeLabel(s.mode));
    m.insert("sourceInput", s.sourceInput);
    m.insert("autoDetected", s.autoDetected);
    m.insert("apbPready", stub::isApbPreadyName(p.name));
    m.insert("apbData",
             stub::isApbPrdataName(p.name) ||
                 stub::isApbPslverrName(p.name));
    list.append(m);
  }
  return list;
}

QVariantList inputOptions(const stub::StubDesign& d, bool addNone) {
  QStringList names;
  for (const stub::Port& p : d.ports) {
    if (p.dir == stub::Dir::Input) { names << p.name; }
  }
  return optionsFrom(names, addNone);
}

}  // namespace

void StubAppController::pushUi() {
  QVariantMap map;
  map.insert("hasFile", hasFile_);
  map.insert("fileName", fileName_);
  map.insert("inputPath", inputPath_);
  map.insert("moduleName", design_.moduleName);
  map.insert("statusText", statusText_);
  map.insert("errorText", errorText_);
  map.insert("codeText", code_);
  map.insert("codeReady", hasFile_ && !code_.isEmpty());
  map.insert("savedPath", savedPath_);
  map.insert("toastText", toastText_);
  map.insert("toastSerial", toastSerial_);
  map.insert("toastOk", toastOk_);
  map.insert("clockName", clock_);
  map.insert("resetName", reset_);
  map.insert("resetActiveLow", resetActiveLow_);
  map.insert("apbDetected", design_.apbDetected);
  map.insert("clockOptions", inputOptions(design_, true));
  map.insert("resetOptions", inputOptions(design_, true));
  map.insert("inputOptions", inputOptions(design_, false));
  map.insert("outputs", outputsToVariant(design_));
  QString suggested;
  if (hasFile_ && !inputPath_.isEmpty()) {
    suggested = QUrl::fromLocalFile(stubPathForInput()).toString();
  }
  map.insert("suggestedUrl", suggested);
  QString savePath;
  if (hasFile_ && !inputPath_.isEmpty()) {
    savePath = savedPath_.isEmpty() ? stubPathForInput() : savedPath_;
  }
  map.insert("savePath", savePath);
  ui_ = map;
  emit uiChanged();
}

void StubAppController::notifyToast(const QString& text, bool ok) {
  toastText_ = text;
  toastOk_ = ok;
  ++toastSerial_;
  pushUi();
}
