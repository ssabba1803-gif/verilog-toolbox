#include "backend/TopAppController.h"
#include "builder/TopBuilder.h"

QVariantList TopAppController::exportInstanceSettings() const {
  QVariantList list;
  for (auto it = instOpts_.constBegin(); it != instOpts_.constEnd(); ++it) {
    const top::InstanceOptions& o = it.value();
    const bool isDefault = o.count == 1 && o.names.isEmpty() &&
        !o.autoNumber && o.shareClockReset && !o.bypass;
    if (isDefault) { continue; }
    QVariantMap m;
    m.insert("file", it.key());
    m.insert("count", o.count);
    m.insert("names", o.names);
    m.insert("autoNumber", o.autoNumber);
    m.insert("shareClockReset", o.shareClockReset);
    m.insert("bypass", o.bypass);
    list.append(m);
  }
  return list;
}

void TopAppController::applyInstanceSettings(const QVariantList& list) {
  instOpts_.clear();
  for (int i = 0; i < list.size(); ++i) {
    const QVariantMap m = list.at(i).toMap();
    const QString file = m.value("file").toString().trimmed();
    if (file.isEmpty()) { continue; }
    top::InstanceOptions o;
    o.count = m.value("count").toInt();
    if (o.count < 1) { o.count = 1; }
    if (o.count > top::kMaxInstancesPerModule) {
      o.count = top::kMaxInstancesPerModule;
    }
    const QStringList names = m.value("names").toStringList();
    for (int n = 0; n < names.size() &&
         n < top::kMaxInstancesPerModule; ++n) {
      QString t = names.at(n).trimmed();
      if (t.size() > 128) { t.truncate(128); }
      o.names << t;
    }
    o.autoNumber = m.value("autoNumber").toBool();
    o.shareClockReset = m.value("shareClockReset", true).toBool();
    o.bypass = m.value("bypass", false).toBool();
    instOpts_.insert(file, o);
  }
  keepOptsOnNextLoad_ = true;
  if (!hasFolder_) {
    pushUi();
    return;
  }
  applyBuild(top::buildFromFolder(folderPath_, topName_, instOpts_,
                                  rowEdits_));
}

void TopAppController::pruneOptions() {
  QStringList keep;
  for (const top::FoundFile& f : last_.files) {
    if (f.recognized) { keep << f.fileName; }
  }
  for (auto it = instOpts_.begin(); it != instOpts_.end();) {
    if (!keep.contains(it.key())) { it = instOpts_.erase(it); }
    else { ++it; }
  }
}
