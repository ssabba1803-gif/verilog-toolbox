#include "exporter/OutputWriter.h"
#include <QDir>
#include <QSaveFile>
#include "exporter/OutputStage.h"
#include "generator/TopGen.h"

namespace apb_demux {

bool writeTextFile(const QString& path, const QString& text, QString& error) {
  QSaveFile f(path);
  if (!f.open(QIODevice::WriteOnly)) {
    error = QString("파일을 쓸 수 없습니다: %1 (%2)")
                .arg(QDir::toNativeSeparators(path), f.errorString());
    return false;
  }
  const QByteArray data = text.toUtf8();
  if (f.write(data) != data.size() || !f.commit()) {
    error = QString("파일 저장에 실패했습니다: %1 (%2)")
                .arg(QDir::toNativeSeparators(path), f.errorString());
    return false;
  }
  return true;
}

bool writeOutputs(const DemuxResult& res, const QString& dir,
                  QStringList& files, QString& error) {
  files.clear();
  error.clear();
  if (!res.ok || res.modules.isEmpty()) {
    error = QStringLiteral("생성할 코드가 없습니다. 점검 항목을 먼저 "
                           "해결하세요.");
    return false;
  }
  QVector<QPair<QString, QString>> items;
  items.append(qMakePair(QStringLiteral("global_define.vh"), res.globalDefine));
  for (const ModuleUnit& unit : res.modules) {
    items.append(qMakePair(unit.fileName, unit.verilog));
  }
  if (!res.topVerilog.isEmpty()) {
    items.append(qMakePair(topFileName(), res.topVerilog));
  }
  QDir d(dir);
  if (!d.exists() && !QDir().mkpath(dir)) {
    error = QString("저장 폴더를 만들 수 없습니다: %1")
                .arg(QDir::toNativeSeparators(dir));
    return false;
  }
  return writeOutputsStaged(items, d, files, error);
}

}  // namespace apb_demux
