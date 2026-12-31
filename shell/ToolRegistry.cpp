#include "ToolRegistry.h"

namespace {
const char* kOrderKey = "sidebar/order";
}  // namespace

ToolRegistry::ToolRegistry(QObject* parent) : ToolRegistry(nullptr, parent) {}

ToolRegistry::ToolRegistry(QSettings* settings, QObject* parent)
    : QObject(parent) {
  if (settings != nullptr) {
    settings_ = settings;
    return;
  }
  settings_ = new QSettings();
  ownedSettings_ = true;
}

ToolRegistry::~ToolRegistry() {
  if (ownedSettings_) { delete settings_; }
}

QStringList ToolRegistry::mergeOrder(const QStringList& defaults,
                                     const QStringList& saved) {
  QStringList out;
  for (const QString& id : saved) {
    if (!defaults.contains(id) || out.contains(id)) { continue; }
    out << id;
  }
  for (const QString& id : defaults) {
    if (!out.contains(id)) { out << id; }
  }
  return out;
}

QVariantList ToolRegistry::tools() const {
  QVariantList list = sidebarTools();
  for (const QString& id : hiddenIds_) { list.append(byId_.value(id)); }
  return list;
}

QVariantList ToolRegistry::sidebarTools() const {
  QVariantList list;
  for (const QString& id : order_) { list.append(byId_.value(id)); }
  return list;
}

void ToolRegistry::rebuild() {
  QStringList saved;
  if (settings_ != nullptr) {
    saved = settings_->value(kOrderKey).toStringList();
  }
  order_ = mergeOrder(defaultIds_, saved);
}

void ToolRegistry::saveOrder() {
  if (settings_ == nullptr) { return; }
  settings_->setValue(kOrderKey, order_);
  settings_->sync();
}

void ToolRegistry::add(const QString& id, const QString& title,
                       const QString& qmlUrl, bool sidebar) {
  QVariantMap entry;
  entry.insert(QStringLiteral("id"), id);
  entry.insert(QStringLiteral("title"), title);
  entry.insert(QStringLiteral("qmlUrl"), qmlUrl);
  entry.insert(QStringLiteral("sidebar"), sidebar);
  byId_.insert(id, entry);
  if (sidebar && !defaultIds_.contains(id)) { defaultIds_ << id; }
  if (!sidebar && !hiddenIds_.contains(id)) { hiddenIds_ << id; }
  rebuild();
  emit toolsChanged();
}

void ToolRegistry::moveUp(int index) {
  if (index <= 0 || index >= order_.size()) { return; }
  order_.swapItemsAt(index - 1, index);
  saveOrder();
  emit toolsChanged();
}

void ToolRegistry::moveDown(int index) {
  if (index < 0 || index >= order_.size() - 1) { return; }
  order_.swapItemsAt(index, index + 1);
  saveOrder();
  emit toolsChanged();
}

void ToolRegistry::resetOrder() {
  order_ = defaultIds_;
  if (settings_ != nullptr) {
    settings_->remove(kOrderKey);
    settings_->sync();
  }
  emit toolsChanged();
}
