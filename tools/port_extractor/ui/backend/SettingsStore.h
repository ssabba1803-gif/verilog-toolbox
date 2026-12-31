#pragma once
#include <QSettings>
#include <QString>

class SettingsStore {
 public:
  SettingsStore();
  explicit SettingsStore(const QString& iniPath);  // 테스트용 .ini 지정
  QString definesText() const;
  QString paramsText() const;
  QString lastDir() const;
  QString outputDir() const;
  void setLastDir(const QString& v);
  void setOutputDir(const QString& v);

 private:
  QSettings s_;
};
