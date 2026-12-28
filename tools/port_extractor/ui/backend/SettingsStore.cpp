#include "SettingsStore.h"
#include <QVariant>

// 통합 앱에서도 기존 VPE 설정 위치를 그대로 쓴다.
SettingsStore::SettingsStore()
    : s_(QSettings::NativeFormat, QSettings::UserScope, "SolSol",
         "VerilogPortExtractor") {}

QString SettingsStore::definesText() const {
  return s_.value("advanced/defines").toString();
}

QString SettingsStore::paramsText() const {
  return s_.value("advanced/parameters").toString();
}

QString SettingsStore::lastDir() const {
  return s_.value("lastDir").toString();
}

QString SettingsStore::outputDir() const {
  return s_.value("outputDir").toString();
}

void SettingsStore::setDefinesText(const QString& v) {
  s_.setValue("advanced/defines", v);
}

void SettingsStore::setParamsText(const QString& v) {
  s_.setValue("advanced/parameters", v);
}

void SettingsStore::setLastDir(const QString& v) { s_.setValue("lastDir", v); }

void SettingsStore::setOutputDir(const QString& v) {
  s_.setValue("outputDir", v);
}
