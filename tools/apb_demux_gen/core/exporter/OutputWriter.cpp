#include "exporter/OutputWriter.h"
#include <QDir>
#include <QFileInfo>
#include <QSaveFile>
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

bool writeTopFile(const DemuxResult& res, QDir& d, QStringList& files,
                  QString& error) {
  if (res.topVerilog.isEmpty()) { return true; }
  const QString topName = topFileName();
  if (!writeTextFile(d.filePath(topName), res.topVerilog, error)) {
    return false;
  }
  files << topName;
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
  QDir d(dir);
  if (!d.exists() && !QDir().mkpath(dir)) {
    error = QString("저장 폴더를 만들 수 없습니다: %1")
                .arg(QDir::toNativeSeparators(dir));
    return false;
  }
  const QString defPath = d.filePath(QStringLiteral("global_define.vh"));
  if (!writeTextFile(defPath, res.globalDefine, error)) { return false; }
  files << QStringLiteral("global_define.vh");
  for (const ModuleUnit& unit : res.modules) {
    const QString path = d.filePath(unit.fileName);
    if (!writeTextFile(path, unit.verilog, error)) { return false; }
    files << unit.fileName;
  }
  if (!res.topVerilog.isEmpty()) {
    return writeTopFile(res, d, files, error);
  }
  return true;
}

}  // namespace apb_demux
