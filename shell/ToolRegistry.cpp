#include "ToolRegistry.h"
#include <QVariantMap>

ToolRegistry::ToolRegistry(QObject* parent) : QObject(parent) {}

void ToolRegistry::add(const QString& id, const QString& title,
                       const QString& subtitle, const QString& qmlUrl) {
  QVariantMap entry;
  entry.insert(QStringLiteral("id"), id);
  entry.insert(QStringLiteral("title"), title);
  entry.insert(QStringLiteral("subtitle"), subtitle);
  entry.insert(QStringLiteral("qmlUrl"), qmlUrl);
  tools_.append(entry);
  emit toolsChanged();
}
